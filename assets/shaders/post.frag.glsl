#version 330 core

uniform sampler2D u_SceneTexture;

in vec2 TexCoord;

out vec4 FragColor;

vec4 apply_bloom(vec4 color) {

    
    return color;
}

vec4 apply_pixelation(vec4 color) {
    float pixel_size = 8.0;
    vec2 uv = TexCoord * vec2(textureSize(u_SceneTexture, 0));
    uv = floor(uv / pixel_size) * pixel_size + pixel_size / 2.0;
    uv /= vec2(textureSize(u_SceneTexture, 0));
    return texture(u_SceneTexture, uv);
}

vec4 apply_post_process(vec4 color) {    
    return apply_pixelation(color);
}

void main() {
    FragColor = apply_post_process(texture(u_SceneTexture, TexCoord));
}