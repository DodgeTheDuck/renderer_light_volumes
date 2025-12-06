#pragma once
#include "core.h"

typedef struct Texture {
    u32 id;
    u32 width;
    u32 height;
} Texture;

bool texture_upload_from_png(Texture* texture, const char* filepath);
void texture_destroy(Texture *texture);
