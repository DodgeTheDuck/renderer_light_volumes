#pragma once
#include "core.h"
#include "mesh.h"
#include "shader.h"
#include "texture.h"
#include "model.h"

bool asset_read_shader_file(const char* filepath, char** out_shader_src);
bool asset_read_png(const char* filepath, u32* out_width, u32* out_height, byte** out_image_data);

typedef enum AssetMeshType {
    ASSET_MESH_UNIT_RECT,
    ASSET_MESH_COUNT
} AssetMeshType;

typedef enum AssetShaderType {
    ASSET_SHADER_BASIC,
    ASSET_SHADER_LIGHT_VOLUME,
    ASSET_SHADER_GBUFFER,
    ASSET_SHADER_GBUFFER_PARTICLE,
    ASSET_SHADER_POST_PROCESS,
    ASSET_SHADER_COUNT
} AssetShaderType;

typedef enum AssetTextureType {
    ASSET_TEXTURE_STONE,
    ASSET_TEXTURE_BRICK_WALL,    
    ASSET_TEXTURE_COUNT
} AssetTextureType;

typedef enum AssetModelType {
    ASSET_MODEL_TORCH,    
    ASSET_MODEL_COUNT
} AssetModelType;

extern Mesh MESHES[ASSET_MESH_COUNT];
extern Shader SHADERS[ASSET_SHADER_COUNT];
extern Texture TEXTURES[ASSET_TEXTURE_COUNT];
extern Model* MODELS[ASSET_MODEL_COUNT];

bool asset_load_meshes(void);
bool asset_load_shaders(void);
bool asset_load_textures(void);
bool asset_load_models(void);

void asset_unload_meshes(void);
void asset_unload_shaders(void);
void asset_unload_textures(void);
void asset_unload_models(void);
