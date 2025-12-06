#pragma once
#include "core.h"
#include "fbo.h"
#include "shader.h"

typedef struct Gfx Gfx;
typedef struct App App;

typedef enum GfxPipelineStageType
{
    GFX_PIPELINE_STAGE_GBUFFER,
    GFX_PIPELINE_STAGE_SHADING,
    GFX_PIPELINE_STAGE_POST_PROCESS,
    GFX_PIPELINE_COUNT
} GfxPipelineStageType;

typedef struct GfxPipelineStage
{
    Fbo *target_fbo;
    Shader *output_shader;
    void (*execute)(struct Gfx *gfx, struct App *app);
} GfxPipelineStage;