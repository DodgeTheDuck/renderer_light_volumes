#include "app.h"
#include "glfw_callbacks.h"
#include "gfx.h"
#include "map.h"
#include "input.h"
#include "assets.h"
#include "renderable.h"
#include "particle.h"
#include "light.h"
#include "gui.h"

static void _tick(App *app, double dt)
{
    gfx_update_camera(app->gfx, (float)dt);
    gfx_tick(app->gfx, dt);
}

static void _render(App *app)
{
    int width, height;
    glfwGetFramebufferSize(app->window, &width, &height);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    gfx_render(app->gfx, app);
    gui_render();

    glfwSwapBuffers(app->window);
    glfwPollEvents();
}

App *app_create(u32 width, u32 height, const char *title)
{
    
    App *app = malloc(sizeof(App));
    if (!app)
        return NULL;

    *app = (App){0};

    if (!glfwInit())
    {
        app_destroy(app);
        return NULL;
    }
    
    glfwSetErrorCallback(error_callback);
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);

    float xscale = 1.0f, yscale = 1.0f;
    GLFWmonitor *monitor = glfwGetPrimaryMonitor();
    if (monitor)
    {
        glfwGetMonitorContentScale(monitor, &xscale, &yscale);
    }
    
    int window_width = (int)(width / xscale);
    int window_height = (int)(height / yscale);
    app->window = glfwCreateWindow(window_width, window_height, title, NULL, NULL);

    if (!app->window)
    {
        app_destroy(app);
        return NULL;
    }

    glfwMakeContextCurrent(app->window);
    gladLoadGL(glfwGetProcAddress);
    glfwSwapInterval(1);

    gui_init(app->window);

    glfwSetKeyCallback(app->window, key_callback);
    glfwSetCursorPosCallback(app->window, cursor_position_callback);
    glfwSetMouseButtonCallback(app->window, mouse_button_callback);
    glfwSetScrollCallback(app->window, scroll_callback);
    glfwSetCharCallback(app->window, char_callback);

    if (!asset_load_meshes() || !asset_load_shaders() ||
        !asset_load_textures() || !asset_load_models())
    {
        app_destroy(app);
        return NULL;
    }

    int framebuffer_width = 0, framebuffer_height = 0;
    glfwGetFramebufferSize(app->window, &framebuffer_width, &framebuffer_height);
    app->gfx = gfx_init((u32)framebuffer_width, (u32)framebuffer_height, app->window);
    if (!app->gfx)
    {
        app_destroy(app);
        return NULL;
    }

    // set up map thing

    app->map = map_create();
    if (!app->map)
    {
        app_destroy(app);
        return NULL;
    }
    map_generate(app->map, 16, 16);

    // create a test scene

    Model *m = MODELS[ASSET_MODEL_TORCH];
    Transform t;
    t.position = (v3){5, 0, 0.5};
    t.scale = (v3){0.03, 0.03, 0.03};
    t.rotation = (v3){0.0, 0.0, 0.0};
    renderable_register(r_model, m, t);

    Model *m2 = MODELS[ASSET_MODEL_TORCH];
    Transform t2;
    t2.position = (v3){10, 0, 0.5};
    t2.scale = (v3){0.03, 0.03, 0.03};
    t2.rotation = (v3){0.0, 0.0, 0.0};
    renderable_register(r_model, m2, t2);

    Particle p;
    p.mesh = &MESHES[ASSET_MESH_UNIT_RECT];
    p.material = (Material){
        .diffuse = (MaterialChannel){
            .color = (v3){0.89, 0.35, 0.13}},
        .emissive = (v3){1.0, 1.0, 1.0},
    };
    p.transform = (Transform){
        .position = (v3){6, 0, 6},
        .scale = (v3){0.04, 0.04, 0.04},
        .rotation = (v3){0.0, 0.0, 0.0}};    
    p.gravity = 0.2f;
    p.lifespan = 0.7f;
    p.acceleration = (v3){0.0f, 2, 0.0f};
    p.prev_position = p.transform.position;

    p.light = (Light){
        .color = (v3){0.89, 0.35, 0.13},
        .intensity = 0.1f,
        .radius = 6.0f
    };

    particle_emitter_create(
        p,
        (v3){5, 0.08, 0.56},
        32.0f,
        0.03f,
        0.5f,
        (v3){0.4f, 0.2f, 0.4f}
    );

    particle_emitter_create(
        p,
        (v3){10, 0.08, 0.56},
        32.0f,
        0.03f,
        0.5f,
        (v3){0.4f, 0.2f, 0.4f}
    );

    ASSERT_NO_GL_ERROR();

    return app;
}

void app_run(App *app)
{
    double last_time = glfwGetTime();
    ASSERT_NOT_NULL(app);
    while (!glfwWindowShouldClose(app->window))
    {
        double current_time = glfwGetTime();
        double dt = current_time - last_time;
        last_time = current_time;        

        _tick(app, dt);
        _render(app);
    }
}

void app_destroy(App *app)
{
    if (app)
    {
        gui_shutdown();
        if (app->gfx)
            gfx_destroy(app->gfx);
        light_shutdown();
        asset_unload_models();
        asset_unload_meshes();
        asset_unload_shaders();
        asset_unload_textures();
        glfwDestroyWindow(app->window);
        glfwTerminate();
        free(app);
    }
}
#pragma endregion
