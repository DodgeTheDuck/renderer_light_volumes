#include "geometry.h"
#include <math.h>
#include <stdlib.h>

// -------------------- Primitives --------------------

void primitive_create_rect(Primitive* primitive, float width, float height) {
    primitive->vertex_count = 4;
    primitive->index_count  = 6;

    primitive->vertices = (Vertex*)malloc(sizeof(Vertex) * primitive->vertex_count);
    primitive->indices  = (u32*)malloc(sizeof(u32) * primitive->index_count);

    float half_width  = width  / 2.0f;
    float half_height = height / 2.0f;

    // positions
    primitive->vertices[0].position = (v3){ -half_width, -half_height, 0.0f };
    primitive->vertices[1].position = (v3){  half_width, -half_height, 0.0f };
    primitive->vertices[2].position = (v3){  half_width,  half_height, 0.0f };
    primitive->vertices[3].position = (v3){ -half_width,  half_height, 0.0f };

    // uvs
    primitive->vertices[0].tex_coords = (v2){ 0.0f, 0.0f };
    primitive->vertices[1].tex_coords = (v2){ 1.0f, 0.0f };
    primitive->vertices[2].tex_coords = (v2){ 1.0f, 1.0f };
    primitive->vertices[3].tex_coords = (v2){ 0.0f, 1.0f };

    // normals
    primitive->vertices[0].normal = (v3){ 0.0f, 0.0f, 1.0f };
    primitive->vertices[1].normal = (v3){ 0.0f, 0.0f, 1.0f };
    primitive->vertices[2].normal = (v3){ 0.0f, 0.0f, 1.0f };
    primitive->vertices[3].normal = (v3){ 0.0f, 0.0f, 1.0f };

    // colors
    primitive->vertices[0].color = (v3){ 1.0f, 1.0f, 1.0f };
    primitive->vertices[1].color = (v3){ 1.0f, 1.0f, 1.0f };
    primitive->vertices[2].color = (v3){ 1.0f, 1.0f, 1.0f };
    primitive->vertices[3].color = (v3){ 1.0f, 1.0f, 1.0f };

    // indices
    primitive->indices[0] = 0;
    primitive->indices[1] = 1;
    primitive->indices[2] = 2;
    primitive->indices[3] = 2;
    primitive->indices[4] = 3;
    primitive->indices[5] = 0;
}

void primitive_destroy(Primitive* primitive) {
    if (!primitive) return;
    free(primitive->vertices);
    free(primitive->indices);
    primitive->vertices     = NULL;
    primitive->indices      = NULL;
    primitive->vertex_count = 0;
    primitive->index_count  = 0;
}

void primitive_create_uv_sphere(Primitive* primitive, float radius, u32 segments, u32 rings)
{
    if (!primitive || segments < 3 || rings < 2)
        return;

    u32 vertex_count = (rings + 1) * (segments + 1);
    u32 index_count = rings * segments * 6;

    primitive->vertices = (Vertex *)malloc(sizeof(Vertex) * vertex_count);
    primitive->indices = (u32 *)malloc(sizeof(u32) * index_count);
    primitive->vertex_count = vertex_count;
    primitive->index_count = index_count;

    if (!primitive->vertices || !primitive->indices)
    {
        primitive_destroy(primitive);
        return;
    }
    
    for (u32 ring = 0; ring <= rings; ++ring)
    {
        float v = (float)ring / (float)rings;
        float phi = v * PI;

        for (u32 seg = 0; seg <= segments; ++seg)
        {
            float u = (float)seg / (float)segments;
            float theta = u * TWO_PI;

            float x = sinf(phi) * cosf(theta);
            float y = cosf(phi);
            float z = sinf(phi) * sinf(theta);

            u32 idx = ring * (segments + 1) + seg;
            Vertex *vert = &primitive->vertices[idx];
            vert->position = (v3){x * radius, y * radius, z * radius};
            vert->normal = (v3){x, y, z};
            vert->tex_coords = (v2){u, v};
            vert->color = (v3){1.0f, 1.0f, 1.0f};
        }
    }
    
    u32 index = 0;
    for (u32 ring = 0; ring < rings; ++ring)
    {
        for (u32 seg = 0; seg < segments; ++seg)
        {
            u32 current = ring * (segments + 1) + seg;
            u32 next = current + segments + 1;

            primitive->indices[index++] = current;
            primitive->indices[index++] = current + 1;
            primitive->indices[index++] = next;

            primitive->indices[index++] = current + 1;
            primitive->indices[index++] = next + 1;
            primitive->indices[index++] = next;
        }
    }
}

// -------------------- Vector  -------------------
v3 v3_add(v3 a, v3 b) {
    return (v3){a.x + b.x, a.y + b.y, a.z + b.z};
}

v3 v3_sub(v3 a, v3 b) {
    return (v3){a.x - b.x, a.y - b.y, a.z - b.z};
}

v3 v3_scale(v3 a, float s) {
    return (v3){a.x * s, a.y * s, a.z * s};
}

// -------------------- Matrix4 --------------------
m4 m4_identity(void) {
    m4 result = (m4){0};
    for (int i = 0; i < 4; ++i) {
        result.m[i][i] = 1.0f;
    }
    return result;
}

m4 m4_translation(float x, float y, float z) {
    m4 result = m4_identity();
    result.m[3][0] = x;    
    result.m[3][1] = y;    
    result.m[3][2] = z;
    return result;
}

m4 m4_scale(float sx, float sy, float sz) {
    m4 result = m4_identity();
    result.m[0][0] = sx;
    result.m[1][1] = sy;
    result.m[2][2] = sz;
    return result;
}

m4 m4_rotation_x(float a) {
    m4 result = m4_identity();
    float c = cosf(a), s = sinf(a);
    
    result.m[1][1] = c;
    result.m[2][1] = -s;
    result.m[1][2] = s;
    result.m[2][2] = c;

    return result;
}

m4 m4_rotation_y(float a) {
    m4 result = m4_identity();
    float c = cosf(a), s = sinf(a);
    result.m[0][0] = c;
    result.m[2][0] = -s;
    result.m[0][2] = s;
    result.m[2][2] = c;
    return result;
}

m4 m4_rotation_z(float a) {
    m4 result = m4_identity();
    float c = cosf(a), s = sinf(a);

    result.m[0][0] = c;
    result.m[1][0] = -s;
    result.m[0][1] = s;
    result.m[1][1] = c;
    return result;
}

m4 m4_multiply(m4 a, m4 b) {
    m4 result = (m4){0};

    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {                
                sum += a.m[k][row] * b.m[col][k];
            }
            result.m[col][row] = sum;
        }
    }
    return result;
}

m4 m4_projection(float fov_rad, float aspect, float near_plane, float far_plane) {
    m4 result = (m4){0};

    float f = 1.0f / tanf(fov_rad * 0.5f);
    float A = far_plane + near_plane;
    float B = near_plane - far_plane;

    result.m[0][0] = f / aspect;
    result.m[1][1] = f;
    result.m[2][2] = A / B;
    result.m[2][3] = -1.0f;
    result.m[3][2] = (2.0f * far_plane * near_plane) / B;

    return result;
}

m4 m4_orthographic(float left, float right,
                   float bottom, float top,
                   float near_plane, float far_plane) {
    m4 result = m4_identity();

    float rl = right - left;
    float tb = top   - bottom;
    float fn = far_plane - near_plane;

    result.m[0][0] =  2.0f / rl;
    result.m[1][1] =  2.0f / tb;
    result.m[2][2] = -2.0f / fn;
    
    result.m[3][0] = -(right + left)   / rl;
    result.m[3][1] = -(top + bottom)   / tb;
    result.m[3][2] = -(far_plane + near_plane) / fn;

    return result;
}

m4 m4_from_transform(Transform t) {
    m4 T  = m4_translation(t.position.x, t.position.y, t.position.z);
    m4 Rx = m4_rotation_x(t.rotation.x);
    m4 Ry = m4_rotation_y(t.rotation.y);
    m4 Rz = m4_rotation_z(t.rotation.z);
    m4 S  = m4_scale(t.scale.x, t.scale.y, t.scale.z);

    m4 R = m4_multiply(Rz, m4_multiply(Ry, Rx));
    return m4_multiply(T, m4_multiply(R, S));
}
