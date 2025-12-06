#pragma once
#include "core.h"

typedef struct Shader
{
    u32 program_id;
} Shader;

bool shader_create(Shader *shader, const char *vertex_src, const char *fragment_src);
void shader_bind(Shader *shader);
void shader_unbind(Shader *shader);
void shader_set_int(Shader *shader, const char *name, int value);
void shader_destroy(Shader *shader);