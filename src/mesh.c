#include "mesh.h"

Mesh mesh_create(const Vertex *vertices, u32 vertex_count, const u32 *indices, u32 index_count)
{
    Mesh mesh;
    mesh.index_count = index_count;

    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);
    glGenBuffers(1, &mesh.ebo);
    glBindVertexArray(mesh.vao);

    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, vertex_count * sizeof(Vertex), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_count * sizeof(u32), indices, GL_STATIC_DRAW);

    // vertex positions
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);

    // vertex normals
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    // vertex texture coordinates
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex_coords));
    glEnableVertexAttribArray(2);    

    // vertex colors
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);    
    ASSERT_NO_GL_ERROR();

    return mesh;
}

Mesh mesh_create_from_prim(const Primitive *primitive)
{
    return mesh_create(primitive->vertices, primitive->vertex_count, primitive->indices, primitive->index_count);
}

Mesh mesh_create_from_verts(const Vertex* vertex_data, u32 vertex_count, const u32* indices, u32 index_count)
{
    return mesh_create(vertex_data, vertex_count, indices, index_count);
}

void mesh_destroy(Mesh *mesh)
{
    if (!mesh)
        return;

    glDeleteVertexArrays(1, &mesh->vao);
    glDeleteBuffers(1, &mesh->vbo);
    glDeleteBuffers(1, &mesh->ebo);
    mesh->vao = mesh->vbo = mesh->ebo = 0;
    mesh->index_count = 0;
}
