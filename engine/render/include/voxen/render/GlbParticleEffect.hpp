#pragma once
#include <algorithm>
#include <voxen/render/OpenBrushCompiledGpu.hpp>
#include <voxen/scene/GlbMeshDecoder.hpp>

namespace voxen::render {
using GltfEffect=voxen::scene::gltf::ParticleEffect;
inline openbrush::PackedMeshes particleMesh(const GltfEffect& effect) {
    openbrush::PackedMeshes mesh;
    uint32_t state=effect.seed;
    auto random=[&] { state=state*1664525u+1013904223u; return float(state>>8)/16777216.f; };
    constexpr float corners[][2]={{-1,-1},{1,-1},{1,1},{-1,1}};
    for(uint32_t i=0;i<effect.density;++i) {
        const float x=random()-.5f,y=random()-.5f,z=random()-.5f;
        const float phase=random()*6.283185307f,r=effect.size*(.35f+.3f*random());
        const bool snow=effect.kind==GltfEffect::Snow;
        for(const auto& corner:corners) {
            const float a=corner[0],b=corner[1];
            openbrush::MeshVertex v{{x+a*r,y+b*r,z},{x,y,z},
                {effect.color[0],effect.color[1],effect.color[2],snow?.85f:1.f},
                {snow?phase:(a+1)/2,snow?a:(1-b)/2,snow?b:phase,snow?r:0}};
            mesh.vertices.push_back(v);
        }
        const auto n=i*4;
        mesh.indices.insert(mesh.indices.end(),{n,n+1,n+2,n,n+2,n+3});
    }
    return mesh;
}

using EffectMatrix=std::array<float,16>;
inline EffectMatrix animatedLocal(const voxen::scene::gltf::Node& node,float time) {
    using Track=voxen::scene::gltf::MotionTrack;
    if(node.tracks.empty())return node.localMatrix;
    auto p=node.translation,s=node.scale; auto q=node.rotation;
    for(const auto& track:node.tracks) {
        auto it=std::upper_bound(track.times.begin(),track.times.end(),time);
        size_t b=std::min<size_t>(it-track.times.begin(),track.times.size()-1);
        size_t a=it==track.times.end()?b:(b?b-1:b);
        float t=(a==b || track.step)?0.f:(time-track.times[a])/(track.times[b]-track.times[a]);
        const auto& v=track.values[a]; const auto& w=track.values[b];
        if(track.path==Track::Rotation) {
            float dot=0;for(int k=0;k<4;++k)dot+=v[k]*w[k];
            float u=1-t, f=t;
            if(std::abs(dot)<.9995f) {
                const float angle=std::acos(std::clamp(std::abs(dot),0.f,1.f));
                u=std::sin(u*angle)/std::sin(angle);f=std::sin(f*angle)/std::sin(angle);
            }
            float norm=0;for(int k=0;k<4;++k){q[k]=u*v[k]+(dot<0?-f:f)*w[k];norm+=q[k]*q[k];}
            if(norm>0)for(float& n:q)n/=std::sqrt(norm);
        } else {
            auto& out=track.path==Track::Scale?s:p;
            for(int k=0;k<3;++k)out[k]=v[k]+t*(w[k]-v[k]);
        }
    }
    const auto [x,y,z,w]=q;
    return {(1-2*(y*y+z*z))*s[0],2*(x*y+w*z)*s[0],2*(x*z-w*y)*s[0],0,
            2*(x*y-w*z)*s[1],(1-2*(x*x+z*z))*s[1],2*(y*z+w*x)*s[1],0,
            2*(x*z+w*y)*s[2],2*(y*z-w*x)*s[2],(1-2*(x*x+y*y))*s[2],0,p[0],p[1],p[2],1};
}
}
