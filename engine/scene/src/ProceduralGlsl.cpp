#include <voxen/scene/GlbMeshDecoder.hpp>
#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <SPIRV/GlslangToSpv.h>
#include <SPIRV/spirv.hpp>
#include <cstdio>

namespace voxen::scene::gltf {
// Compile the same material(position, uv, time) entry point as ShaderLab.
// All inputs are interpolants or push constants. No file includes or descriptors.
std::vector<std::uint32_t> compileMaterial(const std::string& source) {
    static const bool initialized = glslang::InitializeProcess();
    if (!initialized || source.empty() || source.size()>262144) return {};
    const std::string fragment = R"(#version 450
layout(location=0) in vec3 vNormal;
layout(location=1) in vec2 vUv;
layout(location=2) in vec3 vPosition;
layout(location=0) out vec4 outColor;
layout(push_constant) uniform MaterialPush {
    mat4 mvp; vec4 clockScale; vec4 primary; vec4 secondary; vec4 tint;
} vx;
#define uPrimary vx.primary.rgb
#define uSecondary vx.secondary.rgb
#define uFaceTint vx.tint.rgb
#define uScale vx.clockScale.z
#define u_time vx.clockScale.x
#define iTime vx.clockScale.x
#define u_phase vx.clockScale.y
const float uAmbient=1.15, uLighting=1.0;
)" + source + R"(
void main(){
    vec4 c=material(vPosition,vUv,u_time);
    vec3 n=normalize(vNormal)*(gl_FrontFacing?1.0:-1.0);
    float light=uAmbient+0.32*max(dot(n,normalize(vec3(.5,.8,1))),0.0)
                        +0.18*max(dot(n,normalize(vec3(-.8,.2,.5))),0.0);
    outColor=vec4(c.rgb*light,c.a);
}
)";
    glslang::TShader shader(EShLangFragment);
    const char* text=fragment.c_str();
    shader.setStrings(&text,1);
    shader.setEnvInput(glslang::EShSourceGlsl,EShLangFragment,glslang::EShClientVulkan,450);
    shader.setEnvClient(glslang::EShClientVulkan,glslang::EShTargetVulkan_1_0);
    shader.setEnvTarget(glslang::EShTargetSpv,glslang::EShTargetSpv_1_0);
    const auto rules=static_cast<EShMessages>(EShMsgSpvRules|EShMsgVulkanRules);
    if (!shader.parse(GetDefaultResources(),450,false,rules)) {
        std::fprintf(stderr,"Voxen GLSL: %s\n",shader.getInfoLog());
        return {};
    }
    glslang::TProgram program;
    program.addShader(&shader);
    if (!program.link(rules)) return {};
    std::vector<std::uint32_t> words;
    glslang::GlslangToSpv(*program.getIntermediate(EShLangFragment),words);
    // This pipeline has no descriptor sets and enables only core fragment shading.
    for (std::size_t i=5; i<words.size(); i+=words[i]>>16) {
        const auto op=words[i]&0xffff;
        if (op==spv::OpCapability && words[i+1]!=spv::CapabilityShader) return {};
        if (op==spv::OpDecorate && (words[i+2]==spv::DecorationDescriptorSet ||
                                    words[i+2]==spv::DecorationBinding)) return {};
    }
    return words;
}
}
