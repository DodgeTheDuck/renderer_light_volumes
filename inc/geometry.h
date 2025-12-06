#pragma once
#include "core.h"

#define PI 3.14159265358979323846
#define HALF_PI 1.57079632679489661923
#define TWO_PI 6.28318530717958647692

typedef struct v2 {
    float x;
    float y;
} v2;

typedef struct v3 {
    float x;
    float y;
    float z;
} v3;

typedef struct v4 {
    float x;
    float y;
    float z;
    float w;
} v4;

typedef struct m4 {
    float m[4][4];
} m4;

typedef struct Vertex {
    v3 position;
    v3 normal;
    v2 tex_coords;
    v3 color;
} Vertex;

typedef struct Transform {
    v3 position;
    v3 rotation;
    v3 scale;
} Transform;

typedef struct Primitive {
    Vertex* vertices;
    u32 vertex_count;
    u32* indices;
    u32 index_count;
} Primitive;

void primitive_create_rect(Primitive* primitive, float width, float height);
void primitive_create_uv_sphere(Primitive* primitive, float radius, u32 segments, u32 rings);

void primitive_destroy(Primitive* primitive);

v3 v3_add(v3 a, v3 b);
v3 v3_sub(v3 a, v3 b);
v3 v3_scale(v3 a, float s);

m4 m4_projection(float fov_rad, float aspect_ratio, float near_plane, float far_plane);
m4 m4_orthographic(float left, float right, float bottom, float top, float near_plane, float far_plane);
m4 m4_identity();
m4 m4_translation(float x, float y, float z);
m4 m4_scale(float x, float y, float z);
m4 m4_rotation_x(float angle_rad);
m4 m4_rotation_y(float angle_rad);
m4 m4_rotation_z(float angle_rad);
m4 m4_multiply(m4 a, m4 b);

m4 m4_from_transform(Transform transform);
