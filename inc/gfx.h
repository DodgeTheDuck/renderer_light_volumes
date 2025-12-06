#pragma once
#include "core.h"

typedef struct Gfx Gfx;
typedef struct App App;

Gfx* gfx_init(u32 width, u32 height, GLFWwindow* window);
void gfx_toggle_mouse_look(Gfx* gfx);
void gfx_update_camera(Gfx* gfx, float dt);
void gfx_tick(Gfx *gfx, double dt);
void gfx_render(Gfx *gfx, App * app);
m4 gfx_get_view_matrix(Gfx *gfx);
m4 gfx_get_proj_matrix(Gfx *gfx);
void gfx_destroy(Gfx* gfx);