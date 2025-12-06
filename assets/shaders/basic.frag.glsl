#version 330 core

in vec2 TexCoords;
out vec4 FragColor;

uniform sampler2D gPositionTex;
uniform sampler2D gNormalTex;
uniform sampler2D gAlbedoSpecTex;
uniform sampler2D gDepthTex;

uniform float uAmbientStrength;

void main()
{
    float depth = texture(gDepthTex, TexCoords).r;
    if (depth >= 1.0)
        discard;

    vec3 Albedo   = texture(gAlbedoSpecTex, TexCoords).rgb;
    float emissive = texture(gAlbedoSpecTex, TexCoords).a;

    vec3 lighting = uAmbientStrength * Albedo;
    lighting += emissive * Albedo;

    FragColor = vec4(lighting, 1.0);

}
