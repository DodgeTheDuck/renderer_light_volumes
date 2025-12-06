#pragma once
#include "core.h"

typedef struct Gfx Gfx;
typedef struct Map Map;

typedef struct App
{
    u32 window_width;
    u32 window_height;
    GLFWwindow *window;
    Gfx *gfx;
    Map *map;
} App;

App* app_create(u32 width, u32 height, const char *title);
void app_run(App *app);
void app_destroy(App *app);