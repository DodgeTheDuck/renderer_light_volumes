#version 330 core

in VS_OUT {
    vec3 WorldPos;
    vec3 WorldNormal;
    vec2 TexCoords;
    vec3 VertexColor;
} fs_in;

struct Material {
    vec3      albedoRGB;
    sampler2D albedoTex;
    sampler2D normalTex;
    vec3      emissivity;
};

uniform Material uMaterial;

layout(location = 0) out vec4 gPosition;
layout(location = 1) out vec4 gNormal;
layout(location = 2) out vec4 gAlbedoSpec;

void main()
{
    
    gPosition = vec4(fs_in.WorldPos, 1.0);
    
    vec3 N = normalize(fs_in.WorldNormal);
    gNormal.xyz = N;
    gNormal.w   = 1.0; // spare
    
    vec3 texAlbedo = texture(uMaterial.albedoTex, fs_in.TexCoords).rgb;
    vec3 albedo = texAlbedo * uMaterial.albedoRGB * fs_in.VertexColor;

    float emissiveStrength = length(uMaterial.emissivity);

    gAlbedoSpec.rgb = albedo;
    gAlbedoSpec.a   = emissiveStrength;
}
