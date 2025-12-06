#pragma once
#include "core.h"
#include "model.h"
#include "mesh.h"
#include "shader.h"

typedef enum TileType
{
    TILE_TYPE_EMPTY,
    TILE_TYPE_FLOOR,
    TILE_TYPE_COUNT
} TileType;

typedef struct Tile
{
    TileType type;
} Tile;

typedef struct Map
{
    u32 width;
    u32 height;
    Tile **tiles;
    Model **models;
    u32 model_count;
} Map;

Map *map_create(void);
void map_generate(Map *map, u32 width, u32 height);
Tile *map_get_tile(Map *map, u32 x, u32 y);
void map_destroy(Map *map);
