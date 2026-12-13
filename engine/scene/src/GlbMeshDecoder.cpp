#include "voxen/scene/GlbMeshDecoder.hpp"
#include "voxen/scene/GlbAsset.hpp"
#include <cgltf.h>
#define STB_IMAGE_IMPLEMENTATION
#define STBI_NO_STDIO
#include <stb_image.h>
#include <algorithm>
#include <cmath>
#include <nlohmann/json.hpp>
#include <climits>
#include <limits>
#include <memory>
#include <stdexcept>
#include <unordered_map>

namespace voxen::scene::gltf {
namespace {
void check(cgltf_result result, const char* operation) {
    if(result != cgltf_result_success)
        throw std::runtime_error(std::string("glTF: ") + operation + " failed (" +
                                 std::to_string(static_cast<int>(result)) + ")");
}
struct FreeData {
    void operator()(cgltf_data* p) const noexcept { if(p) cgltf_free(p); }
};
template<class T>
int indexOf(const T* item, const T* base, std::size_t count) {
    if(!item || !base) return -1;
    for(std::size_t i=0;i<count;++i) if(base+i==item) return static_cast<int>(i);
    return -1;
}
ParticleEffect readEffect(const cgltf_node& node) {
    for (size_t i=0;i<node.extensions_count;++i) {
        const auto& ext=node.extensions[i];
        if (!ext.data || std::string_view(ext.name)!="VOXEN_particle_effect") continue;
        try {
            const auto j=nlohmann::json::parse(ext.data);
            if (j.at("version")!=1) continue;
            ParticleEffect e;
            const std::string type=j.at("type"), color=j.at("color");
            if (type!="snow" && type!="smoke") continue;
            if (color.size()!=7 || color[0]!='#' || color.find_first_not_of("0123456789abcdefABCDEF",1)!=std::string::npos) continue;
            const auto seed=j.at("seed"), count=j.at("density");
            if (!seed.is_number_unsigned() || seed.get<uint64_t>()>UINT32_MAX ||
                !count.is_number_unsigned() || count.get<uint64_t>()<1 || count.get<uint64_t>()>512) continue;
            e.kind=type=="snow"?ParticleEffect::Snow:ParticleEffect::Smoke;
            e.seed=seed.get<uint32_t>(); e.density=count.get<uint32_t>();
            e.image=j.value("image",-1);
            e.loopSeconds=j.value("loopSeconds",0.f);
            if (!(e.loopSeconds>=0 && e.loopSeconds<=600)) continue;
            e.size=j.at("size"); e.speed=j.at("speed");
            if (!(e.size>=.005f && e.size<=2 && e.speed>=0 && e.speed<=5)) continue;
            for (size_t k=0;k<3;++k) {
                float c=std::stoi(color.substr(1+k*2,2),nullptr,16)/255.f;
                e.color[k]=c<=.04045f ? c/12.92f : std::pow((c+.055f)/1.055f,2.4f);
            }
            return e;
        } catch (const nlohmann::json::exception&) {}
    }
    return {};
}

// ShaderLab bakes a single clip with linear TRS channels. Keep this path
// scoped to effect-bearing scenes so ordinary model previews stay static.
void readEffectMotion(const cgltf_animation& animation,const std::unordered_map<const cgltf_node*,size_t>& ids,
                      std::vector<Node>& nodes) {
    size_t remaining=2000000;
    for (size_t i=0;i<animation.channels_count;++i) {
        const auto& channel=animation.channels[i];
        const auto target=ids.find(channel.target_node);
        if (target==ids.end() || !channel.sampler) continue;
        const auto& sampler=*channel.sampler;
        if (sampler.interpolation!=cgltf_interpolation_type_linear && sampler.interpolation!=cgltf_interpolation_type_step) continue;
        MotionTrack track;
        switch(channel.target_path) {
            case cgltf_animation_path_type_translation: track.path=MotionTrack::Translation; break;
            case cgltf_animation_path_type_scale: track.path=MotionTrack::Scale; break;
            case cgltf_animation_path_type_rotation: track.path=MotionTrack::Rotation; break;
            default: continue;
        }
        const size_t n=sampler.input->count, dimensions=track.path==MotionTrack::Rotation?4:3;
        if (!n || n!=sampler.output->count || n>remaining) throw std::runtime_error("Invalid effect motion track");
        remaining-=n;
        track.step=sampler.interpolation==cgltf_interpolation_type_step;
        track.times.resize(n); track.values.resize(n);
        for (size_t k=0;k<n;++k) {
            if (!cgltf_accessor_read_float(sampler.input,k,&track.times[k],1) ||
                !cgltf_accessor_read_float(sampler.output,k,track.values[k].data(),dimensions) ||
                !std::isfinite(track.times[k]) || (k && track.times[k]<=track.times[k-1]))
                throw std::runtime_error("Invalid effect motion sample");
        }
        nodes[target->second].tracks.push_back(std::move(track));
    }
}

void readShaders(const cgltf_data& data,MeshAsset& output) {
    std::unordered_map<std::string,int> programs;
    output.materials.resize(data.materials_count);
    for (size_t i=0;i<data.materials_count;++i) {
        const auto& material=data.materials[i];
        for (size_t j=0;j<material.extensions_count;++j) {
            const auto& ext=material.extensions[j];
            if (!ext.data || std::string_view(ext.name)!="VOXEN_procedural_material") continue;
            try {
                const auto json=nlohmann::json::parse(ext.data);
                if (json.at("version")!=1) continue;
                const auto source=json.at("source").get<std::string>();
                if (source.empty() || source.size()>262144) continue;
                auto scalar=[&](const char* key,float min,float max) {
                    const float v=json.at(key).get<float>();
                    if (!std::isfinite(v) || v<min || v>max) throw std::invalid_argument(key);
                    return v;
                };
                auto color=[&](const char* key) {
                    auto rgb=json.at(key).get<std::array<float,3>>();
                    for (float v:rgb) if (!std::isfinite(v) || v<0 || v>1) throw std::invalid_argument(key);
                    return std::array<float,4>{rgb[0],rgb[1],rgb[2],1};
                };
                MaterialShader shader;
                shader.duration=scalar("duration",.1f,600);
                shader.speed=scalar("speed",0,3);
                shader.offset=scalar("offset",0,shader.duration);
                shader.scale=scalar("scale",.001f,100);
                shader.primary=color("primary"); shader.secondary=color("secondary"); shader.tint=color("tint");
                auto found=programs.find(source);
                if (found==programs.end()) {
                    auto words=compileMaterial(source);
                    int id=-1;
                    if (!words.empty()) {
                        id=static_cast<int>(output.programs.size());
                        output.programs.push_back(std::move(words));
                    }
                    found=programs.emplace(source,id).first;
                }
                shader.program=found->second;
                output.materials[i]=shader;
            } catch (const nlohmann::json::exception&) {
                // Malformed optional extension: use the glTF base material.
            } catch (const std::invalid_argument&) {}
        }
    }
}

}

MeshAsset decodeMeshGlb(const std::vector<std::uint8_t>& bytes, const Limits& limits) {
    // Validate GLB framing before asking cgltf to parse the document.
    (void)decodeGlb(bytes, limits.maxFileBytes);
    cgltf_options options{};
    cgltf_data* raw=nullptr;
    check(cgltf_parse(&options, bytes.data(), bytes.size(), &raw), "parse");
    std::unique_ptr<cgltf_data,FreeData> data(raw);
    // Reject external buffers / images: v1 is a self-contained GLB importer.
    for(cgltf_size i=0;i<data->buffers_count;++i)
        if(data->buffers[i].uri)
            throw std::runtime_error("glTF: external buffer URI is unsupported");
    if(data->nodes_count>limits.maxNodes)
        throw std::runtime_error("glTF: node budget exceeded");
    check(cgltf_load_buffers(&options, data.get(), nullptr), "load embedded buffer");
    check(cgltf_validate(data.get()), "validate");

    if(data->images_count>64)throw std::runtime_error("glTF: too many embedded images");
    MeshAsset output;
    readShaders(*data,output);
    output.images.reserve(data->images_count);
    for(cgltf_size i=0;i<data->images_count;++i) {
        EmbeddedImage image;
        const auto& src=data->images[i];
        if(src.buffer_view && src.buffer_view->buffer &&
           src.buffer_view->buffer->data && src.mime_type &&
           (std::string(src.mime_type)=="image/png" ||
            std::string(src.mime_type)=="image/jpeg") &&
           src.buffer_view->size<=limits.maxEmbeddedImageBytes) {
            const auto* base=static_cast<const std::uint8_t*>(src.buffer_view->buffer->data);
            const auto offset=src.buffer_view->offset;
            const auto length=src.buffer_view->size;
            if(offset<=src.buffer_view->buffer->size &&
               length<=src.buffer_view->buffer->size-offset) {
                image.encoded.assign(base+offset,base+offset+length);
                image.mimeType=src.mime_type;
                int w=0,h=0,channels=0;
                // Refuse giant decoded images before allocating RGBA memory.
                if(image.encoded.size()<=static_cast<size_t>(INT_MAX) &&
                   stbi_info_from_memory(image.encoded.data(),
                       static_cast<int>(image.encoded.size()),&w,&h,&channels) &&
                   w>0 && h>0 && w<=4096 && h<=4096 &&
                   static_cast<uint64_t>(w)*h<=16u*1024u*1024u) {
                    stbi_uc* rgba=stbi_load_from_memory(image.encoded.data(),
                        static_cast<int>(image.encoded.size()),&w,&h,&channels,4);
                    if(rgba) {
                        image.rgba.assign(rgba,rgba+static_cast<size_t>(w)*h*4);
                        image.width=w;image.height=h;
                        stbi_image_free(rgba);
                    }
                }
            }
        }
        output.images.push_back(std::move(image));
    }
    std::size_t totalVertices=0, totalIndices=0;
    std::unordered_map<const cgltf_mesh*,std::vector<std::uint32_t>> meshCache;
    auto loadMesh=[&](const cgltf_mesh* mesh)->const std::vector<std::uint32_t>& {
        const auto existing=meshCache.find(mesh);
        if(existing!=meshCache.end()) return existing->second;
        std::vector<std::uint32_t> refs;
        for(cgltf_size p=0;p<mesh->primitives_count;++p) {
            const auto& src=mesh->primitives[p];
            if(src.type!=cgltf_primitive_type_triangles)
                throw std::runtime_error("glTF: only TRIANGLES supported in v1");
            const cgltf_accessor *positions=nullptr,*normals=nullptr,*uvs=nullptr;
            for(cgltf_size a=0;a<src.attributes_count;++a) {
                const auto& attribute=src.attributes[a];
                if(attribute.type==cgltf_attribute_type_position)positions=attribute.data;
                else if(attribute.type==cgltf_attribute_type_normal)normals=attribute.data;
                else if(attribute.type==cgltf_attribute_type_texcoord && attribute.index==0)uvs=attribute.data;
            }
            if(!positions || positions->type!=cgltf_type_vec3)
                throw std::runtime_error("glTF: missing VEC3 POSITION");
            const std::size_t vertexCount=positions->count;
            // Older cgltf releases can mishandle zero-length accessors.
            if(vertexCount==0 || (src.indices && src.indices->count==0))
                throw std::runtime_error("glTF: empty geometry accessor");
            const std::size_t indexCount=src.indices?src.indices->count:vertexCount;
            if(vertexCount>limits.maxVertices-totalVertices ||
               indexCount>limits.maxIndices-totalIndices || indexCount%3)
                throw std::runtime_error("glTF: geometry budget / triangles invalid");
            if(normals && (normals->type!=cgltf_type_vec3 || normals->count!=vertexCount))
                throw std::runtime_error("glTF: inconsistent normals");
            if(uvs && (uvs->type!=cgltf_type_vec2 || uvs->count!=vertexCount))
                throw std::runtime_error("glTF: inconsistent UV");
            Primitive dst;
            dst.vertices.resize(vertexCount);
            dst.indices.reserve(indexCount);
            for(std::size_t v=0;v<vertexCount;++v) {
                auto& vertex=dst.vertices[v];
                if(!cgltf_accessor_read_float(positions,v,vertex.position.data(),3))
                    throw std::runtime_error("glTF: unreadable positions");
                if(normals && !cgltf_accessor_read_float(normals,v,vertex.normal.data(),3))
                    throw std::runtime_error("glTF: unreadable normals");
                if(uvs && !cgltf_accessor_read_float(uvs,v,vertex.uv.data(),2))
                    throw std::runtime_error("glTF: unreadable UV");
            }
            for(std::size_t j=0;j<indexCount;++j) {
                auto idx=src.indices?cgltf_accessor_read_index(src.indices,j):j;
                if(idx>=vertexCount) throw std::runtime_error("glTF: index out of bounds");
                dst.indices.push_back(static_cast<std::uint32_t>(idx));
            }
            if(src.material) {
                dst.materialIndex=indexOf(src.material,data->materials,data->materials_count);
                const auto& pbr=src.material->pbr_metallic_roughness;
                std::copy_n(pbr.base_color_factor,4,dst.baseColor.data());
                dst.metallic=pbr.metallic_factor;
                dst.roughness=pbr.roughness_factor;
                if(pbr.base_color_texture.texture &&
                   pbr.base_color_texture.texture->image &&
                   pbr.base_color_texture.texcoord==0)
                    dst.baseColorTexture=indexOf(pbr.base_color_texture.texture->image,
                                                 data->images,data->images_count);
            }
            refs.push_back(static_cast<std::uint32_t>(output.primitives.size()));
            output.primitives.push_back(std::move(dst));
            totalVertices+=vertexCount;
            totalIndices+=indexCount;
        }
        return meshCache.emplace(mesh,std::move(refs)).first->second;
    };

    // Only traverse the selected glTF scene (or the first scene), not orphan nodes.
    const cgltf_scene* scene=data->scene ? data->scene :
                               (data->scenes_count?&data->scenes[0]:nullptr);
    if(!scene) throw std::runtime_error("glTF: no scene");
    // Non-recursive traversal prevents stack exhaustion from hostile documents.
    struct Entry { const cgltf_node* node; int parent; };
    std::vector<Entry> pending;
    for(cgltf_size i=scene->nodes_count;i>0;--i)
        pending.push_back({scene->nodes[i-1],-1});
    std::unordered_map<const cgltf_node*,size_t> nodeIds;
    size_t particles=0;
    while(!pending.empty()) {
        const auto item=pending.back(); pending.pop_back();
        if(output.nodes.size()>=limits.maxNodes)
            throw std::runtime_error("glTF: scene traversal budget exceeded");
        Node node;
        nodeIds.emplace(item.node,output.nodes.size());
        node.parent=item.parent;
        node.effect=readEffect(*item.node);
        particles+=node.effect.density;
        if (particles>limits.maxVertices/4) throw std::runtime_error("GLB particle budget exceeded");
        cgltf_node_transform_local(item.node,node.localMatrix.data());
        if (item.node->has_translation) std::copy_n(item.node->translation,3,node.translation.begin());
        if (item.node->has_rotation) std::copy_n(item.node->rotation,4,node.rotation.begin());
        if (item.node->has_scale) std::copy_n(item.node->scale,3,node.scale.begin());
        if(item.node->name) node.name=item.node->name;
        cgltf_node_transform_world(item.node,node.worldMatrix.data());
        if(item.node->mesh) node.primitives=loadMesh(item.node->mesh);
        const auto idx=static_cast<int>(output.nodes.size());
        output.nodes.push_back(std::move(node));
        for(cgltf_size i=item.node->children_count;i>0;--i)
            pending.push_back({item.node->children[i-1],idx});
    }
    if (particles && data->animations_count) readEffectMotion(data->animations[0],nodeIds,output.nodes);
    return output;
}
MeshAsset loadMeshGlb(const std::filesystem::path& file,const Limits& limits) {
    // Prefer app-private, trusted asset paths supplied by the scene repository.
    // Read the complete GLB once. decodeMeshGlb validates the container
    // before cgltf parses it; avoid duplicating the full JSON/BIN chunks.
    std::ifstream stream(file,std::ios::binary|std::ios::ate);
    if(!stream) throw std::runtime_error("glTF: cannot open file");
    const auto size=stream.tellg();
    if(size<0 || static_cast<std::uintmax_t>(size)>limits.maxFileBytes)
        throw std::runtime_error("glTF: invalid file size");
    std::vector<std::uint8_t> bytes(static_cast<std::size_t>(size));
    stream.seekg(0);
    if(!stream.read(reinterpret_cast<char*>(bytes.data()),static_cast<std::streamsize>(bytes.size())))
        throw std::runtime_error("glTF: truncated file");
    return decodeMeshGlb(bytes,limits);
}
} // namespace voxen::scene::gltf
