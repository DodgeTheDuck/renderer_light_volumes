#include "model.h"

Model * model_create(Mesh mesh, Material material, bool owns_mesh)
{
    Model *model = malloc(sizeof(Model));
    model->mesh = mesh;
    model->material = material;
    model->owns_mesh = owns_mesh;
    return model;
}

void model_destroy(Model *model)
{
    if (!model)
        return;

    if (model->owns_mesh)
    {
        mesh_destroy(&model->mesh);
    }
    free(model);
}
