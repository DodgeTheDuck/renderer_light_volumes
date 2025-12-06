#pragma once
#include "core.h"
#include "texture.h"
#include "shader.h"

typedef struct MaterialChannel
{
    v3 color;
    Texture texture;
} MaterialChannel;

typedef struct Material
{
    MaterialChannel diffuse;
    MaterialChannel normal;
    Shader shader;
    v3 emissive;
} Material;