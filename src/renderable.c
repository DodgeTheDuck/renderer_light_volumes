#include "renderable.h"
#include "texture.h"
#include "model.h"
#include "pipeline.h"

u64 renderable_count = 0;
Renderable* renderables[MAX_RENDERABLES] = {0};

void renderable_register(void (*draw_func)(Renderable* self, m4 view_matrix, m4 projection_matrix, GfxPipelineStageType type), Model* model, Transform transform)
{
    if (renderable_count >= MAX_RENDERABLES) {        
        return;
    }
    Renderable* renderable = (Renderable*)malloc(sizeof(Renderable));
    renderable->draw = draw_func;
    renderable->transform = transform;
    renderable->model = model;
    renderables[renderable_count++] = renderable;
}

void renderable_clear(void)
{
    for (u64 i = 0; i < renderable_count; i++)
    {
        free(renderables[i]);
        renderables[i] = NULL;
    }
    renderable_count = 0;
}
void r_model(Renderable* renderable, m4 view_matrix, m4 projection_matrix, GfxPipelineStageType type)
{
    Model* model = renderable->model;
    
    GLint program = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &program);

    GLint model_loc = glGetUniformLocation(program, "uModel");
    GLint view_loc  = glGetUniformLocation(program, "uView");
    GLint proj_loc  = glGetUniformLocation(program, "uProjection");

    m4 model_matrix = m4_from_transform(renderable->transform);

    glUniformMatrix4fv(view_loc,  1, GL_FALSE, &view_matrix.m[0][0]);
    glUniformMatrix4fv(proj_loc,  1, GL_FALSE, &projection_matrix.m[0][0]);
    glUniformMatrix4fv(model_loc, 1, GL_FALSE, &model_matrix.m[0][0]);
    // colors
    GLint albedoRGBLoc = glGetUniformLocation(program, "uMaterial.albedoRGB");
    glUniform3f(albedoRGBLoc,
                model->material.diffuse.color.x,
                model->material.diffuse.color.y,
                model->material.diffuse.color.z);

    // emissive
    GLint emissivityLoc = glGetUniformLocation(program, "uMaterial.emissivity");
    glUniform3f(emissivityLoc,
                model->material.emissive.x,
                model->material.emissive.y,
                model->material.emissive.z);

    // bind albedo texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, model->material.diffuse.texture.id);
    GLint albedoTexLoc = glGetUniformLocation(program, "uMaterial.albedoTex");
    glUniform1i(albedoTexLoc, 0);

    // bind normal texture
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, model->material.normal.texture.id);
    GLint normalTexLoc = glGetUniformLocation(program, "uMaterial.normalTex");
    glUniform1i(normalTexLoc, 1);

    // render mesh
    glBindVertexArray(model->mesh.vao);
    glDrawElements(GL_TRIANGLES, model->mesh.index_count, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
