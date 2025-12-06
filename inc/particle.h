#pragma once
#include "core.h"
#include "material.h"
#include "light.h"

#define MAX_PARTICLES 1024
#define MAX_PARTICLE_EMITTERS 1024
#define PARTICLE_LIGHT_NONE ((u32)-1)

typedef struct Mesh Mesh;

typedef struct Particle
{
    Mesh *mesh;
    Transform transform;
    Material material;
    float lifespan;
    float gravity;
    v3 initial_velocity;
    v3 acceleration;
    v3 prev_position;
    Light light;
    u32 light_index;
} Particle;

typedef struct ParticleEmitter
{
    Particle particles[MAX_PARTICLES];
    u32 num_particles;
    v3 position;
    Particle prototype;
    float emission_rate;
    float emission_accumulator;

    // variations
    float size_variation;
    float lifetime_variation;
    v3 velocity_variation;
    v3 color_variation;
} ParticleEmitter;

extern ParticleEmitter PARTICLE_EMITTERS[MAX_PARTICLE_EMITTERS];
extern u32 num_particle_emitters;

void particle_emitter_create(Particle prototype, v3 position, float emission_rate, float size_variation, float lifetime_variation, v3 velocity_variation);
void particle_emitter_update(ParticleEmitter *emitter, double dt);
void particle_emitter_remove_particle(ParticleEmitter *emitter, u32 index);
void particle_emitter_emit(ParticleEmitter *emitter, u32 count, float dt);
void particle_emitter_draw(ParticleEmitter *emitter, m4 view_matrix, m4 projection_matrix);
u64 particle_total_count(void);
void particle_emitters_clear(void);
