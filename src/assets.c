#include "assets.h"
#include <lodepng.h>
#include <tinyobj.h>

Mesh MESHES[ASSET_MESH_COUNT];
Shader SHADERS[ASSET_SHADER_COUNT];
Texture TEXTURES[ASSET_TEXTURE_COUNT];
Model *MODELS[ASSET_MODEL_COUNT];

static void _get_file_data(void *ctx, const char *filename, const int is_mtl,
                           const char *obj_filename, char **data, size_t *len)
{

    FILE *file = fopen(filename, "rb");
    if (!file)
    {
        *data = NULL;
        *len = 0;
        return;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    *data = (char *)malloc(length);
    if (!*data)
    {
        fclose(file);
        *len = 0;
        return;
    }

    fread(*data, 1, length, file);
    *len = length;

    fclose(file);
}

bool asset_read_shader_file(const char *filepath, char **out_shader_src)
{
    FILE *file = fopen(filepath, "r");
    if (!file)
    {
        return false;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    *out_shader_src = (char *)malloc(length + 1);
    if (!*out_shader_src)
    {
        fclose(file);
        return false;
    }

    fread(*out_shader_src, 1, length, file);
    (*out_shader_src)[length] = '\0';

    fclose(file);
    return true;
}

bool asset_read_png(const char *filepath, u32 *out_width, u32 *out_height, byte **out_image_data)
{
    unsigned width, height;
    unsigned char *image_data = NULL;

    unsigned error = lodepng_decode32_file(&image_data, &width, &height, filepath);
    if (error)
    {
        return false;
    }

    *out_width = (u32)width;
    *out_height = (u32)height;
    *out_image_data = (byte *)image_data;

    return true;
}

bool asset_load_meshes(void)
{
    {
        Primitive rect_primitive;
        primitive_create_rect(&rect_primitive, 1.0f, 1.0f);
        MESHES[ASSET_MESH_UNIT_RECT] = mesh_create_from_prim(&rect_primitive);
        primitive_destroy(&rect_primitive);
    }
    return true;
}

bool asset_load_shaders(void)
{
    bool ok = true;
    {
        char *vertex_shader_src = NULL;
        char *fragment_shader_src = NULL;
        bool block_ok = asset_read_shader_file("assets/shaders/basic.vert.glsl", &vertex_shader_src);
        block_ok &= asset_read_shader_file("assets/shaders/basic.frag.glsl", &fragment_shader_src);
        if (block_ok)
        {
            block_ok &= shader_create(&SHADERS[ASSET_SHADER_BASIC], vertex_shader_src, fragment_shader_src);
        }
        ok &= block_ok;
        free(vertex_shader_src);
        free(fragment_shader_src);
    }
    {
        char *vertex_shader_src = NULL;
        char *fragment_shader_src = NULL;
        bool block_ok = asset_read_shader_file("assets/shaders/light_volume.vert.glsl", &vertex_shader_src);
        block_ok &= asset_read_shader_file("assets/shaders/light_volume.frag.glsl", &fragment_shader_src);
        if (block_ok)
        {
            block_ok &= shader_create(&SHADERS[ASSET_SHADER_LIGHT_VOLUME], vertex_shader_src, fragment_shader_src);
        }
        ok &= block_ok;
        free(vertex_shader_src);
        free(fragment_shader_src);
    }
    {
        char *vertex_shader_src = NULL;
        char *fragment_shader_src = NULL;
        bool block_ok = asset_read_shader_file("assets/shaders/gbuffer.vert.glsl", &vertex_shader_src);
        block_ok &= asset_read_shader_file("assets/shaders/gbuffer.frag.glsl", &fragment_shader_src);
        if (block_ok)
        {
            block_ok &= shader_create(&SHADERS[ASSET_SHADER_GBUFFER], vertex_shader_src, fragment_shader_src);
        }
        ok &= block_ok;
        free(vertex_shader_src);
        free(fragment_shader_src);
    }
    {
        char *vertex_shader_src = NULL;
        char *fragment_shader_src = NULL;
        bool block_ok = asset_read_shader_file("assets/shaders/gbuffer_particle.vert.glsl", &vertex_shader_src);
        block_ok &= asset_read_shader_file("assets/shaders/gbuffer_particle.frag.glsl", &fragment_shader_src);
        if (block_ok)
        {
            block_ok &= shader_create(&SHADERS[ASSET_SHADER_GBUFFER_PARTICLE], vertex_shader_src, fragment_shader_src);
        }
        ok &= block_ok;
        free(vertex_shader_src);
        free(fragment_shader_src);
    }
    {
        char *vertex_shader_src = NULL;
        char *fragment_shader_src = NULL;
        bool block_ok = asset_read_shader_file("assets/shaders/post.vert.glsl", &vertex_shader_src);
        block_ok &= asset_read_shader_file("assets/shaders/post.frag.glsl", &fragment_shader_src);
        if (block_ok)
        {
            block_ok &= shader_create(&SHADERS[ASSET_SHADER_POST_PROCESS], vertex_shader_src, fragment_shader_src);
        }
        ok &= block_ok;
        free(vertex_shader_src);
        free(fragment_shader_src);
    }
    return ok;
}

bool asset_load_textures(void)
{

    Texture *stone_texture = &TEXTURES[ASSET_TEXTURE_STONE];
    if (!texture_upload_from_png(stone_texture, "assets/textures/stone.png"))
        return false;

    Texture *brick_wall_texture = &TEXTURES[ASSET_TEXTURE_BRICK_WALL];
    if (!texture_upload_from_png(brick_wall_texture, "assets/textures/brick-wall.png"))
    {
        texture_destroy(stone_texture);
        return false;
    }

    return true;
}

bool asset_load_models(void)
{

    //TODO: make model loading generic at some point
    bool ok = true;
    bool created_model = false;
    {
        tinyobj_attrib_t attrib;
        tinyobj_shape_t *shapes = NULL;
        size_t num_shapes = 0;
        tinyobj_material_t *materials = NULL;
        size_t num_materials = 0;
        unsigned int flags = TINYOBJ_FLAG_TRIANGULATE;

        int ret = tinyobj_parse_obj(&attrib, &shapes, &num_shapes, &materials, &num_materials,
                                    "assets/models/torch.obj",
                                    _get_file_data, NULL, flags);

        if (ret != TINYOBJ_SUCCESS)
        {
            ok = false;
            tinyobj_attrib_free(&attrib);
            tinyobj_shapes_free(shapes, num_shapes);
            tinyobj_materials_free(materials, num_materials);
            return ok;
        }

        if (num_shapes > 0)
        {
            
            tinyobj_shape_t *shape = &shapes[0];
            size_t num_faces = shape->length;
            size_t vertex_count = num_faces * 3; // 3 verts per face

            Vertex *vertices = malloc(sizeof(Vertex) * vertex_count);
            unsigned int *indices = malloc(sizeof(unsigned int) * vertex_count);
            if (!vertices || !indices)
            {
                free(vertices);
                free(indices);
                ok = false;
                tinyobj_attrib_free(&attrib);
                tinyobj_shapes_free(shapes, num_shapes);
                tinyobj_materials_free(materials, num_materials);
                return ok;
            }

            for (size_t i = 0; i < num_faces; i++)
            {
                for (size_t j = 0; j < 3; j++)
                {
                    size_t v = i * 3 + j; // vertex index

                    tinyobj_vertex_index_t idx =
                        attrib.faces[(shape->face_offset + i) * 3 + j];

                    Vertex *vertex = &vertices[v];

                    vertex->position.x = attrib.vertices[idx.v_idx * 3 + 0];
                    vertex->position.y = attrib.vertices[idx.v_idx * 3 + 1];
                    vertex->position.z = attrib.vertices[idx.v_idx * 3 + 2];

                    if (idx.vn_idx >= 0)
                    {
                        vertex->normal.x = attrib.normals[idx.vn_idx * 3 + 0];
                        vertex->normal.y = attrib.normals[idx.vn_idx * 3 + 1];
                        vertex->normal.z = attrib.normals[idx.vn_idx * 3 + 2];
                    }
                    else
                    {
                        vertex->normal = (v3){0.0f, 0.0f, 0.0f};
                    }

                    if (idx.vt_idx >= 0)
                    {
                        vertex->tex_coords.x = attrib.texcoords[idx.vt_idx * 2 + 0];
                        vertex->tex_coords.y = attrib.texcoords[idx.vt_idx * 2 + 1];
                    }
                    else
                    {
                        vertex->tex_coords = (v2){0.0f, 0.0f};
                    }

                    if(attrib.material_ids[i] >= 0)
                    {
                        tinyobj_material_t *mat = &materials[attrib.material_ids[i]];
                        vertex->color.x = mat->diffuse[0];
                        vertex->color.y = mat->diffuse[1];
                        vertex->color.z = mat->diffuse[2];
                    }
                    else
                    {
                        vertex->color = (v3){1.0f, 1.0f, 1.0f};
                    }

                    indices[v] = (unsigned int)v; //TODO: proper indexing
                }

            }

            // assume there is at least one material
            Material material = {
                .shader = SHADERS[ASSET_SHADER_BASIC],
            };

            Mesh mesh = mesh_create_from_verts(
                vertices,
                vertex_count,
                indices,
                (unsigned int)vertex_count
            );
            
            Model *torch = model_create(mesh, material, true);
            if (!torch)
            {
                mesh_destroy(&mesh);
                ok = false;
            }
            else
            {
                MODELS[ASSET_MODEL_TORCH] = torch;
                created_model = true;
            }

            free(vertices);
            free(indices);
        }

        tinyobj_attrib_free(&attrib);
        tinyobj_shapes_free(shapes, num_shapes);
        tinyobj_materials_free(materials, num_materials);
    }

    return ok && created_model;
}

void asset_unload_meshes(void)
{
    for (int i = 0; i < ASSET_MESH_COUNT; i++)
    {
        mesh_destroy(&MESHES[i]);
    }
}

void asset_unload_shaders(void)
{
    for (int i = 0; i < ASSET_SHADER_COUNT; i++)
    {
        shader_destroy(&SHADERS[i]);
    }
}

void asset_unload_textures(void)
{
    for (int i = 0; i < ASSET_TEXTURE_COUNT; i++)
    {
        texture_destroy(&TEXTURES[i]);
    }
}

void asset_unload_models(void)
{
    for (int i = 0; i < ASSET_MODEL_COUNT; i++)
    {
        model_destroy(MODELS[i]);
        MODELS[i] = NULL;
    }
}
