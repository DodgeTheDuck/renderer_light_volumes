#pragma once
#include "core.h"

typedef struct Fbo {
    GLuint id;
    int width;
    int height;
    int color_count;
    GLuint color_textures[3];
    GLuint depth_texture;
} Fbo;

bool fbo_create(Fbo* fbo, int width, int height);
bool fbo_create_gbuffer(Fbo* fbo, int width, int height);
void fbo_bind(Fbo* fbo);
void fbo_unbind(void);
void fbo_destroy(Fbo* fbo);