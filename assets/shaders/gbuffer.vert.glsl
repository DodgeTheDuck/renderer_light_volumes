#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;
layout(location = 3) in vec3 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out VS_OUT {
    vec3 WorldPos;
    vec3 WorldNormal;
    vec2 TexCoords;
    vec3 VertexColor;
} vs_out;

void main()
{
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vs_out.WorldPos = worldPos.xyz;

    mat3 normalMatrix = mat3(transpose(inverse(uModel)));
    vs_out.WorldNormal = normalize(normalMatrix * aNormal);

    vs_out.TexCoords   = aTexCoords;
    vs_out.VertexColor = aColor;

    gl_Position = uProjection * uView * worldPos;
}