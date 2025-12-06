#pragma once
#include "core.h"
#include "geometry.h"

#define MAX_RENDERABLES 1024

typedef struct Renderable Renderable;
typedef struct Model Model;
typedef enum GfxPipelineStageType GfxPipelineStageType;

typedef struct Renderable
{
    Model *model;
    Transform transform;
    void (*draw)(Renderable *self, m4 view_matrix, m4 projection_matrix, GfxPipelineStageType stage);
} Renderable;

extern Renderable *renderables[MAX_RENDERABLES];
extern u64 renderable_count;

void renderable_register(void (*draw_func)(Renderable *self, m4 view_matrix, m4 projection_matrix, GfxPipelineStageType stage), Model *model, Transform transform);
void renderable_clear(void);

void r_model(Renderable *renderable, m4 view_matrix, m4 projection_matrix, GfxPipelineStageType stage);
