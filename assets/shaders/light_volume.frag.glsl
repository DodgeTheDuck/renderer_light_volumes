#version 330 core

out vec4 FragColor;

uniform sampler2D gPositionTex;
uniform sampler2D gNormalTex;
uniform sampler2D gAlbedoSpecTex;
uniform sampler2D gDepthTex;

uniform vec2 uScreenSize;
uniform vec3 uCameraPos;

struct Light {
    vec3 position;
    float radius;
    vec3 color;
    float intensity;
};

uniform Light uLight;

void main()
{
    vec2 uv = gl_FragCoord.xy / uScreenSize;
    float depth = texture(gDepthTex, uv).r;
    if (depth >= 1.0)
        discard;

    vec3 WorldPos = texture(gPositionTex, uv).xyz;
    vec3 Normal   = normalize(texture(gNormalTex, uv).xyz);
    if (length(Normal) < 0.0001)
        discard;
    vec3 Albedo   = texture(gAlbedoSpecTex, uv).rgb;

    vec3 L = uLight.position - WorldPos;
    float dist = length(L);
    if (dist > uLight.radius)
        discard;

    L = L / dist;

    float atten = 1.0 - clamp(dist / uLight.radius, 0.0, 1.0);

    float NdotL = max(dot(Normal, L), 0.0);
    vec3 diffuse = NdotL * Albedo * uLight.color * uLight.intensity * atten;

    vec3 V = normalize(uCameraPos - WorldPos);
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(Normal, H), 0.0), 32.0);
    vec3 specular = 0.5 * spec * uLight.color * uLight.intensity * atten;

    FragColor = vec4(diffuse + specular, 1.0);
}
