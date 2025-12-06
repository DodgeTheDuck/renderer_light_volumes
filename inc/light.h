#pragma once
#include "core.h"

#define INITIAL_LIGHT_CAPACITY 64

typedef struct Light {
    v3 position;
    float radius;
    v3 color;
    float intensity;
} Light;

extern Light *LIGHTS;
extern u32 num_lights;

u32 light_add(Light light);
void light_update(u32 index, Light light);
bool light_remove(u32 index);
void light_clear(void);
void light_shutdown(void);
