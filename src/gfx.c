#include "gfx.h"
#include "assets.h"
#include "texture.h"
#include "shader.h"
#include "mesh.h"
#include "map.h"
#include "app.h"
#include "renderable.h"
#include "input.h"
#include "light.h"
#include "particle.h"
#include <pipeline.h>

typedef struct Camera
{
    v3 position;
    float yaw;
    float pitch;
} Camera;

typedef struct Gfx
{
    u32 width;
    u32 height;
    m4 projection_matrix;
    m4 view_matrix;
    float cam_move_speed;
    float cam_last_mouse_x;
    float cam_last_mouse_y;
    bool mouse_look_enabled;
    bool mouse_look_toggled_last_frame;
    GLFWwindow *window;
    Camera camera;
    GfxPipelineStage pipeline[GFX_PIPELINE_COUNT];
    Mesh framebuffer_mesh;
    Mesh light_volume_mesh;
} Gfx;

static void _gfx_bind_gbuffer_textures(Shader *shader, Fbo *gbuf)
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, gbuf->color_textures[0]); // position
    glUniform1i(glGetUniformLocation(shader->program_id, "gPositionTex"), 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, gbuf->color_textures[1]); // normal
    glUniform1i(glGetUniformLocation(shader->program_id, "gNormalTex"), 1);

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, gbuf->color_textures[2]); // albedo+spec
    glUniform1i(glGetUniformLocation(shader->program_id, "gAlbedoSpecTex"), 2);

    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, gbuf->depth_texture);
    glUniform1i(glGetUniformLocation(shader->program_id, "gDepthTex"), 3);
}

void _gfx_render_gbuffer(Gfx *gfx, App *app)
{
    GfxPipelineStage *render_stage = &gfx->pipeline[GFX_PIPELINE_STAGE_GBUFFER];
    fbo_bind(render_stage->target_fbo);

    glViewport(0, 0, gfx->width, gfx->height);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    // bind gbuffer shader
    shader_bind(render_stage->output_shader);

    for (u64 i = 0; i < renderable_count; i++)
    {
        renderables[i]->draw(renderables[i], gfx->view_matrix, gfx->projection_matrix, GFX_PIPELINE_STAGE_GBUFFER);
    }

    shader_bind(&SHADERS[ASSET_SHADER_GBUFFER_PARTICLE]);

    for (u32 i = 0; i < num_particle_emitters; i++)
    {
        particle_emitter_draw(&PARTICLE_EMITTERS[i], gfx_get_view_matrix(app->gfx), gfx_get_proj_matrix(app->gfx));
    }

    fbo_unbind();
}

void _gfx_render_shading(Gfx *gfx, App *app)
{
    GfxPipelineStage *render_stage = &gfx->pipeline[GFX_PIPELINE_STAGE_SHADING];
    GfxPipelineStage *gbuf_stage = &gfx->pipeline[GFX_PIPELINE_STAGE_GBUFFER];
    Fbo *gbuf = gbuf_stage->target_fbo;

    fbo_bind(render_stage->target_fbo);

    glViewport(0, 0, gfx->width, gfx->height);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // TODO: make render passes more granular
    Shader *base_shader = &SHADERS[ASSET_SHADER_BASIC];
    shader_bind(base_shader);
    _gfx_bind_gbuffer_textures(base_shader, gbuf);
    glUniform1f(glGetUniformLocation(base_shader->program_id, "uAmbientStrength"), 0.01f);
    glBindVertexArray(gfx->framebuffer_mesh.vao);
    glDrawElements(GL_TRIANGLES, gfx->framebuffer_mesh.index_count, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    Shader *shader = render_stage->output_shader;
    shader_bind(shader);
    _gfx_bind_gbuffer_textures(shader, gbuf);
    
    glUniform3f(glGetUniformLocation(shader->program_id, "uCameraPos"),
                gfx->camera.position.x,
                gfx->camera.position.y,
                gfx->camera.position.z);

    glUniform2f(glGetUniformLocation(shader->program_id, "uScreenSize"),
                (float)gfx->width, (float)gfx->height);

    glUniformMatrix4fv(glGetUniformLocation(shader->program_id, "uView"),
                       1, GL_FALSE, &gfx->view_matrix.m[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shader->program_id, "uProjection"),
                       1, GL_FALSE, &gfx->projection_matrix.m[0][0]);

    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFunc(GL_ONE, GL_ONE);
    glEnable(GL_CULL_FACE);
    glDepthMask(GL_FALSE);

    glBindVertexArray(gfx->light_volume_mesh.vao);

    for (u32 i = 0; i < num_lights; ++i)
    {
        Light *light = &LIGHTS[i];

        v3 cam_vec = {
            gfx->camera.position.x - light->position.x,
            gfx->camera.position.y - light->position.y,
            gfx->camera.position.z - light->position.z};
        float cam_dist = sqrtf(cam_vec.x * cam_vec.x + cam_vec.y * cam_vec.y + cam_vec.z * cam_vec.z);
        glCullFace(cam_dist < light->radius ? GL_BACK : GL_FRONT);

        glUniform3f(glGetUniformLocation(shader->program_id, "uLight.position"),
                    light->position.x, light->position.y, light->position.z);
        glUniform1f(glGetUniformLocation(shader->program_id, "uLight.radius"), light->radius);
        glUniform3f(glGetUniformLocation(shader->program_id, "uLight.color"),
                    light->color.x, light->color.y, light->color.z);
        glUniform1f(glGetUniformLocation(shader->program_id, "uLight.intensity"), light->intensity);

        Transform transform = {0};
        transform.position = light->position;
        transform.scale = (v3){light->radius, light->radius, light->radius};

        m4 model_matrix = m4_from_transform(transform);
        glUniformMatrix4fv(glGetUniformLocation(shader->program_id, "uModel"),
                           1, GL_FALSE, &model_matrix.m[0][0]);

        glDrawElements(GL_TRIANGLES, gfx->light_volume_mesh.index_count,
                       GL_UNSIGNED_INT, 0);
    }

    glBindVertexArray(0);
    glDepthMask(GL_TRUE);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
}

void _gfx_post_process(Gfx *gfx, App *app)
{
    GfxPipelineStage *render_stage = &gfx->pipeline[GFX_PIPELINE_STAGE_SHADING];
    GfxPipelineStage *post_process_stage = &gfx->pipeline[GFX_PIPELINE_STAGE_POST_PROCESS];

    fbo_unbind();

    glViewport(0, 0, gfx->width, gfx->height);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    Shader *post_process_shader = post_process_stage->output_shader;
    shader_bind(post_process_shader);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, render_stage->target_fbo->color_textures[0]);
    shader_set_int(post_process_shader, "u_SceneTexture", 0);

    glBindVertexArray(gfx->framebuffer_mesh.vao);
    glDrawElements(GL_TRIANGLES, gfx->framebuffer_mesh.index_count, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

static void gfx_apply_mouse_mode(Gfx *gfx)
{
    if (!gfx || !gfx->window)
        return;

    int cursor_mode = gfx->mouse_look_enabled ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL;
    glfwSetInputMode(gfx->window, GLFW_CURSOR, cursor_mode);

    if (glfwRawMouseMotionSupported())
    {
        glfwSetInputMode(
            gfx->window,
            GLFW_RAW_MOUSE_MOTION,
            gfx->mouse_look_enabled ? GLFW_TRUE : GLFW_FALSE);
    }

    MouseState *mouse_state = input_get_mouse_state();
    if (mouse_state)
    {
        gfx->cam_last_mouse_x = mouse_state->x;
        gfx->cam_last_mouse_y = mouse_state->y;
    }
}

Gfx *gfx_init(u32 width, u32 height, GLFWwindow *window)
{
    // allocate gfx
    Gfx *gfx = malloc(sizeof(Gfx));
    if (!gfx)
        return NULL;
    memset(gfx, 0, sizeof(Gfx));

    gfx->projection_matrix = m4_projection(45.0f * (PI / 180.0f), (float)width / (float)height, 0.1f, 100.0f);
    gfx->view_matrix = m4_translation(0.0f, 0.0f, -3.0f);

    gfx->cam_move_speed = 2.0f;
    gfx->width = width;
    gfx->height = height;
    gfx->window = window;
    gfx->mouse_look_enabled = false;
    gfx_apply_mouse_mode(gfx);

    gfx->camera.position = (v3){5.0f, 0.0f, 5.0f};
    gfx->camera.yaw = 0.0f;
    gfx->camera.pitch = 0.0f;

    Primitive fb_primitive = {0};
    primitive_create_rect(&fb_primitive, 2.0f, 2.0f);
    gfx->framebuffer_mesh = mesh_create_from_prim(&fb_primitive);
    primitive_destroy(&fb_primitive);

    Primitive sphere_primitive = (Primitive){0};
    primitive_create_uv_sphere(&sphere_primitive, 1.0f, 24, 16);
    if (sphere_primitive.vertices && sphere_primitive.indices)
    {
        gfx->light_volume_mesh = mesh_create_from_prim(&sphere_primitive);
    }
    primitive_destroy(&sphere_primitive);

    GfxPipelineStage *gbuffer_pass = &gfx->pipeline[GFX_PIPELINE_STAGE_GBUFFER];
    gbuffer_pass->target_fbo = malloc(sizeof(Fbo));
    if (gbuffer_pass->target_fbo)
        memset(gbuffer_pass->target_fbo, 0, sizeof(Fbo));
    if (!gbuffer_pass->target_fbo || !fbo_create_gbuffer(gbuffer_pass->target_fbo, gfx->width, gfx->height))
        goto fail;
    gbuffer_pass->execute = _gfx_render_gbuffer;
    gbuffer_pass->output_shader = &SHADERS[ASSET_SHADER_GBUFFER];

    GfxPipelineStage *shading_pass = &gfx->pipeline[GFX_PIPELINE_STAGE_SHADING];
    shading_pass->target_fbo = malloc(sizeof(Fbo));
    if (shading_pass->target_fbo)
        memset(shading_pass->target_fbo, 0, sizeof(Fbo));
    if (!shading_pass->target_fbo || !fbo_create(shading_pass->target_fbo, gfx->width, gfx->height))
        goto fail;
    shading_pass->execute = _gfx_render_shading;
    shading_pass->output_shader = &SHADERS[ASSET_SHADER_LIGHT_VOLUME];

    // final output, no fbo
    GfxPipelineStage *post_process_stage = &gfx->pipeline[GFX_PIPELINE_STAGE_POST_PROCESS];
    post_process_stage->execute = _gfx_post_process;
    post_process_stage->output_shader = &SHADERS[ASSET_SHADER_POST_PROCESS];

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    light_clear();

    return gfx;

fail:
    gfx_destroy(gfx);
    return NULL;
}

void gfx_update_camera(Gfx *gfx, float dt)
{
    
    MouseState *mouse_state = input_get_mouse_state();
    float mouse_dx = mouse_state->x - gfx->cam_last_mouse_x;
    float mouse_dy = mouse_state->y - gfx->cam_last_mouse_y;

    gfx->cam_last_mouse_x = mouse_state->x;
    gfx->cam_last_mouse_y = mouse_state->y;

    if (gfx->mouse_look_enabled)
    {
        float sensitivity = 0.001f;
        gfx->camera.yaw += mouse_dx * sensitivity;
        gfx->camera.pitch -= mouse_dy * sensitivity;
        
        if (gfx->camera.pitch > PI / 2.0f)
            gfx->camera.pitch = PI / 2.0f;
        if (gfx->camera.pitch < -PI / 2.0f)
            gfx->camera.pitch = -PI / 2.0f;
    }
    
    float yaw = gfx->camera.yaw;

    v3 forward_flat = {sinf(yaw), 0.0f, -cosf(yaw)};
    v3 right_flat = {cosf(yaw), 0.0f, sinf(yaw)};

    float speed = gfx->cam_move_speed * dt;

    KeyState *key_w = input_get_key_state(GLFW_KEY_W);
    KeyState *key_s = input_get_key_state(GLFW_KEY_S);
    KeyState *key_d = input_get_key_state(GLFW_KEY_D);
    KeyState *key_a = input_get_key_state(GLFW_KEY_A);
    KeyState *key_space = input_get_key_state(GLFW_KEY_SPACE);

    if (key_w && key_w->pressed)
    {
        gfx->camera.position.x += forward_flat.x * speed;
        gfx->camera.position.z += forward_flat.z * speed;
    }
    if (key_s && key_s->pressed)
    {
        gfx->camera.position.x -= forward_flat.x * speed;
        gfx->camera.position.z -= forward_flat.z * speed;
    }
    if (key_d && key_d->pressed)
    {
        gfx->camera.position.x += right_flat.x * speed;
        gfx->camera.position.z += right_flat.z * speed;
    }
    if (key_a && key_a->pressed)
    {
        gfx->camera.position.x -= right_flat.x * speed;
        gfx->camera.position.z -= right_flat.z * speed;
    }

    if (key_space && !key_space->pressed)
    {
        gfx->mouse_look_toggled_last_frame = false;
    }

    if (key_space && key_space->pressed && !gfx->mouse_look_toggled_last_frame)
    {
        gfx->mouse_look_toggled_last_frame = true;
        gfx->mouse_look_enabled = !gfx->mouse_look_enabled;
        gfx_apply_mouse_mode(gfx);
    }

    // final view matrix calculation
    m4 rotation_y = m4_rotation_y(-gfx->camera.yaw);
    m4 rotation_x = m4_rotation_x(-gfx->camera.pitch);
    m4 rotation = m4_multiply(rotation_x, rotation_y);
    m4 translation = m4_translation(-gfx->camera.position.x,
                                    -gfx->camera.position.y,
                                    -gfx->camera.position.z);

    gfx->view_matrix = m4_multiply(rotation, translation);
}

void gfx_tick(Gfx *gfx, double dt) {
    for(u32 i = 0; i < num_particle_emitters; i++) {
        particle_emitter_update(&PARTICLE_EMITTERS[i], dt);
    }
    
}

void gfx_render(Gfx *gfx, App *app)
{
    for (int i = 0; i < GFX_PIPELINE_COUNT; i++)
    {
        GfxPipelineStage *stage = &gfx->pipeline[i];
        if (stage->execute)
        {
            stage->execute(gfx, app);
        }
    }
}

void gfx_toggle_mouse_look(Gfx *gfx)
{
    gfx->mouse_look_enabled = !gfx->mouse_look_enabled;
    gfx_apply_mouse_mode(gfx);
}

m4 gfx_get_proj_matrix(Gfx *gfx)
{
    return gfx->projection_matrix;
}

m4 gfx_get_view_matrix(Gfx *gfx)
{
    return gfx->view_matrix;
}

void gfx_destroy(Gfx *gfx)
{
    if (!gfx)
        return;
    for (int i = 0; i < GFX_PIPELINE_COUNT; i++)
    {
        GfxPipelineStage *stage = &gfx->pipeline[i];
        if (stage->target_fbo)
        {
            fbo_destroy(stage->target_fbo);
            free(stage->target_fbo);
            stage->target_fbo = NULL;
        }
    }
    mesh_destroy(&gfx->framebuffer_mesh);
    mesh_destroy(&gfx->light_volume_mesh);
    free(gfx);
}
