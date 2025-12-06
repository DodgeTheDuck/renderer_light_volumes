#include "gui.h"

#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_IO
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT
#define NK_IMPLEMENTATION
#define NK_GLFW_GL3_IMPLEMENTATION
#include <nuklear.h>
#include <nuklear_glfw_gl3.h>

#include "renderable.h"
#include "particle.h"
#include "light.h"

#define MAX_VERTEX_BUFFER 512 * 1024
#define MAX_ELEMENT_BUFFER 128 * 1024

struct nk_glfw glfw = {0};
struct nk_context *ctx;

void gui_init(GLFWwindow *window)
{
    ctx = nk_glfw3_init(&glfw, window, NK_GLFW3_INSTALL_CALLBACKS);
    
    struct nk_font_atlas *atlas;
    nk_glfw3_font_stash_begin(&glfw, &atlas);    
    nk_glfw3_font_stash_end(&glfw);
}

void gui_shutdown(void)
{
    nk_glfw3_shutdown(&glfw);
}

void gui_render(void)
{
    nk_glfw3_new_frame(&glfw);

    if (nk_begin(ctx, "Hello World", nk_rect(50, 50, 230, 250),
        NK_WINDOW_BORDER|NK_WINDOW_MOVABLE|NK_WINDOW_SCALABLE|
        NK_WINDOW_MINIMIZABLE|NK_WINDOW_TITLE))
    {
        nk_layout_row_dynamic(ctx, 28, 1);
        
        // FPS
        float fps = 1.0f / glfw.ctx.delta_time_seconds;
        char bufa[64];
        snprintf(bufa, sizeof(bufa), "FPS: %.2f", fps);
        nk_label(ctx, bufa, NK_TEXT_LEFT);

        // renderable count
        u32 n_renderables = renderable_count;
        char bufb[64];
        snprintf(bufb, sizeof(bufb), "Renderables: %u", n_renderables);
        nk_label(ctx, bufb, NK_TEXT_LEFT);

        // particle count
        u64 n_particles = particle_total_count();
        char bufc[64];
        snprintf(bufc, sizeof(bufc), "Particles: %llu", n_particles);
        nk_label(ctx, bufc, NK_TEXT_LEFT);

        // light count
        u32 n_lights = num_lights;
        char bufd[64];
        snprintf(bufd, sizeof(bufd), "Lights: %u", n_lights);
        nk_label(ctx, bufd, NK_TEXT_LEFT);

    }
    nk_end(ctx);

    nk_glfw3_render(&glfw, NK_ANTI_ALIASING_ON, MAX_VERTEX_BUFFER, MAX_ELEMENT_BUFFER);
}

void gui_on_key(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    nk_glfw3_key_callback(window, key, scancode, action, mods);
}

void gui_on_char(GLFWwindow *window, unsigned int codepoint)
{
    nk_glfw3_char_callback(window, codepoint);
}

void gui_on_mouse_button(GLFWwindow *window, int button, int action, int mods)
{
    nk_glfw3_mouse_button_callback(window, button, action, mods);
}

void gui_on_scroll(GLFWwindow *window, double xoffset, double yoffset)
{
    nk_gflw3_scroll_callback(window, xoffset, yoffset);
}

void gui_on_cursor_pos(GLFWwindow *window, double xpos, double ypos)
{

}