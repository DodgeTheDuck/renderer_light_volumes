#include "map.h"
#include "geometry.h"
#include "texture.h"
#include "renderable.h"
#include "model.h"
#include "assets.h"

static void _map_build_renderables(Map *map)
{

    Material floor_material = {
        .diffuse = {
            .color = {1.0f, 1.0f, 1.0f},
            .texture = TEXTURES[ASSET_TEXTURE_STONE]},
        .shader = SHADERS[ASSET_SHADER_BASIC]};

    Material wall_material = {
        .diffuse = {
            .color = {1.0f, 1.0f, 1.0f},
            .texture = TEXTURES[ASSET_TEXTURE_STONE]},
        .shader = SHADERS[ASSET_SHADER_BASIC]};

    Material ceiling_material = {
        .diffuse = {
            .color = {1.0f, 1.0f, 1.0f},
            .texture = TEXTURES[ASSET_TEXTURE_STONE]},
        .shader = SHADERS[ASSET_SHADER_BASIC]};

    Mesh tile_mesh = MESHES[ASSET_MESH_UNIT_RECT];

    Model *floor_model = model_create(tile_mesh, floor_material, false);
    Model *wall_model = model_create(tile_mesh, wall_material, false);
    Model *ceiling_model = model_create(tile_mesh, ceiling_material, false);

    map->model_count = 3;
    map->models = malloc(sizeof(Model *) * map->model_count);
    map->models[0] = floor_model;
    map->models[1] = wall_model;
    map->models[2] = ceiling_model;

    u32 width = map->width;
    u32 height = map->height;

    for (u32 y = 0; y < height; y++)
    {
        for (u32 x = 0; x < width; x++)
        {
            Tile *tc = map_get_tile(map, x, y);     // centre tile
            Tile *tn = map_get_tile(map, x, y - 1); // north tile
            Tile *te = map_get_tile(map, x + 1, y); // east tile
            Tile *ts = map_get_tile(map, x, y + 1); // south tile
            Tile *tw = map_get_tile(map, x - 1, y); // west tile

            if (tc->type == TILE_TYPE_FLOOR)
            {
                Transform tile_transform = {
                    .position = {(float)x, -0.5f, (float)y},
                    .rotation = {-HALF_PI, 0.0f, 0.0f},
                    .scale = {1.0f, 1.0f, 1.0f}};

                renderable_register(r_model, floor_model, tile_transform);

                Transform ceiling_transform = {
                    .position = {(float)x, 0.5f, (float)y},
                    .rotation = {HALF_PI, 0.0f, 0.0f},
                    .scale = {1.0f, 1.0f, 1.0f}};

                renderable_register(r_model, ceiling_model, ceiling_transform);

                if(!tn || tn->type == TILE_TYPE_EMPTY)
                {
                    Transform wall_transform = {
                        .position = {(float)x, 0.0f, (float)y - 0.5f},
                        .rotation = {0.0f, 0.0f, 0.0f},
                        .scale = {1.0f, 1.0f, 1.0f}};
                    renderable_register(r_model, wall_model, wall_transform);
                }
                if(!te || te->type == TILE_TYPE_EMPTY)
                {
                    Transform wall_transform = {
                        .position = {(float)x + 0.5f, 0.0f, (float)y},
                        .rotation = {0.0f, HALF_PI, 0.0f},
                        .scale = {1.0f, 1.0f, 1.0f}};
                    renderable_register(r_model, wall_model, wall_transform);
                }
                if(!ts || ts->type == TILE_TYPE_EMPTY)
                {
                    Transform wall_transform = {
                        .position = {(float)x, 0.0f, (float)y + 0.5f},
                        .rotation = {0.0f, -PI, 0.0f},
                        .scale = {1.0f, 1.0f, 1.0f}};
                    renderable_register(r_model, wall_model, wall_transform);
                }
                if(!tw || tw->type == TILE_TYPE_EMPTY)
                {
                    Transform wall_transform = {
                        .position = {(float)x - 0.5f, 0.0f, (float)y},
                        .rotation = {0.0f, -HALF_PI, 0.0f},
                        .scale = {1.0f, 1.0f, 1.0f}};
                    renderable_register(r_model, wall_model, wall_transform);
                }
            

            }
        }
    }
}

Map *map_create(void)
{
    Map *map = malloc(sizeof(Map));
    memset(map, 0, sizeof(Map));
    return map;
}

void map_generate(Map *map, u32 width, u32 height)
{

    map->tiles = malloc(sizeof(Tile *) * width * height);
    memset(map->tiles, 0, sizeof(Tile *) * width * height);
    map->width = width;
    map->height = height;

    for (u32 y = 0; y < height; y++)
    {
        for (u32 x = 0; x < width; x++)
        {
            Tile *tile = malloc(sizeof(Tile));
            memset(tile, 0, sizeof(Tile));

            if (x == 0 || y == 0 || x == width - 1 || y == height - 1)
            {
                tile->type = TILE_TYPE_EMPTY;
            }
            else
            {
                tile->type = TILE_TYPE_FLOOR;
            }
            map->tiles[y * width + x] = tile;            
        }
    }
    _map_build_renderables(map);
}

Tile *map_get_tile(Map *map, u32 x, u32 y)
{
    if (x >= map->width || y >= map->height)
        return NULL;
    return map->tiles[y * map->width + x];
}

void map_destroy(Map *map)
{
    if (!map)
        return;

    if (map->tiles)
    {
        for (u32 i = 0; i < map->width * map->height; i++)
        {
            free(map->tiles[i]);
        }
        free(map->tiles);
    }

    if (map->models)
    {
        for (u32 i = 0; i < map->model_count; i++)
        {
            model_destroy(map->models[i]);
        }
        free(map->models);
    }

    free(map);
}
