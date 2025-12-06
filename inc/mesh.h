#pragma once
#include "core.h"
#include "geometry.h"

typedef struct Mesh
{
    u32 vao;
    u32 vbo;
    u32 ebo;
    u32 index_count;
}   Mesh;

Mesh mesh_create(const Vertex *vertices, u32 vertex_count, const u32 *indices, u32 index_count);
Mesh mesh_create_from_prim(const Primitive *primitive);
Mesh mesh_create_from_verts(const Vertex* vertex_data, u32 vertex_count, const u32* indices, u32 index_count);
void mesh_destroy(Mesh *mesh);
