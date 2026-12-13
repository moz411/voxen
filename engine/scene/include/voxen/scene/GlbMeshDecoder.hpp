#pragma once
// Runtime GLB mesh decoder built around cgltf (MIT, jkuhlmann/cgltf).
// CPU-only output: scene nodes, transforms, vertices, indices, PBR factors.
// Rendering/uploads and texture decoding are separate follow-up work.
#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace voxen::scene::gltf {
struct Vertex {
    std::array<float,3> position{};
    std::array<float,3> normal{};
    std::array<float,2> uv{};
};
struct Primitive {
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
    std::array<float,4> baseColor{1,1,1,1};
    float metallic=1.f;
    float roughness=1.f;
    int materialIndex=-1;
    int baseColorTexture=-1;
    // Material textures intentionally not uploaded at this stage.
};
struct Node {
    std::string name;
    int parent=-1;
    std::array<float,16> worldMatrix{};
    std::vector<std::uint32_t> primitives;
};
struct EmbeddedImage {
    std::vector<std::uint8_t> encoded;
    std::string mimeType;
    std::vector<std::uint8_t> rgba;
    int width=0, height=0;
};
struct MaterialShader {
    int program=-1;
    float speed=0, duration=1, offset=0, scale=1;
    std::array<float,4> primary{}, secondary{}, tint{};
};
std::vector<std::uint32_t> compileMaterial(const std::string& source);
struct MeshAsset {
    std::vector<MaterialShader> materials;
    std::vector<std::vector<std::uint32_t>> programs;
    std::vector<Primitive> primitives;
    std::vector<Node> nodes;
    std::vector<EmbeddedImage> images;
};
struct Limits {
    std::size_t maxFileBytes=64u*1024u*1024u;
    std::size_t maxVertices=2'000'000;
    std::size_t maxIndices=6'000'000;
    std::size_t maxNodes=2048;
    std::size_t maxEmbeddedImageBytes=32u*1024u*1024u;
};
MeshAsset decodeMeshGlb(const std::vector<std::uint8_t>& bytes, const Limits& limits={});
MeshAsset loadMeshGlb(const std::filesystem::path& path, const Limits& limits={});
} // namespace voxen::scene::gltf
