#pragma once
#include "geometry.h"
#include "mesh.h"
#include "material.h"

typedef struct Model
{
    Mesh mesh;
    Material material;
    bool owns_mesh;
} Model;

Model *model_create(Mesh mesh, Material material, bool owns_mesh);
void model_destroy(Model *model);
