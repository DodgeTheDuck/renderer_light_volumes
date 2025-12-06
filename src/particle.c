#include "particle.h"
#include "mesh.h"
#include <stdlib.h>

ParticleEmitter PARTICLE_EMITTERS[MAX_PARTICLE_EMITTERS];
u32 num_particle_emitters = 0;

static void particle_patch_light_indices(u32 old_index, u32 new_index)
{
    for (u32 e = 0; e < num_particle_emitters; e++)
    {
        ParticleEmitter *emitter = &PARTICLE_EMITTERS[e];
        for (u32 p = 0; p < emitter->num_particles; p++)
        {
            if (emitter->particles[p].light_index == old_index)
            {
                emitter->particles[p].light_index = new_index;
            }
        }
    }
}

void particle_emitter_create(Particle prototype, v3 position, float emission_rate, float size_variation, float lifetime_variation, v3 velocity_variation)
{
    if (num_particle_emitters >= MAX_PARTICLE_EMITTERS)
        return;

    ParticleEmitter *emitter = &PARTICLE_EMITTERS[num_particle_emitters++];
    emitter->prototype = prototype;
    emitter->prototype.light_index = PARTICLE_LIGHT_NONE;
    emitter->position = position;
    emitter->emission_rate = emission_rate;
    emitter->emission_accumulator = 0.0f;

    // Set variations
    emitter->size_variation = size_variation;
    emitter->lifetime_variation = lifetime_variation;
    emitter->velocity_variation = velocity_variation;
    emitter->num_particles = 0;
    return;
}

void particle_emitter_update(ParticleEmitter *emitter, double dt)
{

    float dt_f = (float)dt;
    float dt2 = dt_f * dt_f;

    // check for emit
    emitter->emission_accumulator += emitter->emission_rate * dt_f;
    u32 emit_count = (u32)emitter->emission_accumulator;
    if (emit_count > 0)
    {
        particle_emitter_emit(emitter, emit_count, dt_f);
        emitter->emission_accumulator -= (float)emit_count;
    }

    // update particles
    for (u32 i = 0; i < emitter->num_particles; i++)
    {
        Particle *p = &emitter->particles[i];

        // Simple lifespan
        p->lifespan -= dt_f;
        if (p->lifespan <= 0.0f)
        {
            particle_emitter_remove_particle(emitter, i);            
            i--;
            continue;
        }

        // Constant acceleration + gravity
        v3 accel = p->acceleration;
        accel.y -= p->gravity;

        // Verlet integration
        v3 current = p->transform.position;
        v3 prev = p->prev_position;

        // x_new = 2*x - x_prev + a*dt^2
        v3 displacement = v3_sub(current, prev);

        // Time-scaled damping (approx. 0.98 at 60fps)
        float damping = powf(0.98f, dt_f * 60.0f);
        displacement = v3_scale(displacement, damping);

        v3 accel_term = v3_scale(accel, dt2);

        v3 next = v3_add(current, v3_add(displacement, accel_term));

        p->prev_position = current;
        p->transform.position = next;

        // Update light position if any
        if(p->light_index != (u32)-1) {
            p->light.position = p->transform.position;
            light_update(p->light_index, p->light);
        }
        
    }
}

void particle_emitter_emit(ParticleEmitter *emitter, u32 count, float dt_f)
{
    for (u32 i = 0; i < count; i++)
    {
        if (emitter->num_particles >= MAX_PARTICLES)
            break;

        Particle new_particle = emitter->prototype;
        new_particle.acceleration = emitter->prototype.acceleration;        
        new_particle.transform.position = emitter->position;
                
        new_particle.lifespan = emitter->prototype.lifespan;


        // TODO: make particles less hacky

        // add variations
        float size_variation = ((float)(rand() % 1000) / 1000.0f - 0.5f) * emitter->size_variation;
        new_particle.transform.scale.x += size_variation;
        new_particle.transform.scale.y += size_variation;
        new_particle.transform.scale.z += size_variation;

        float lifetime_variation = ((float)(rand() % 1000) / 1000.0f - 0.5f) * emitter->lifetime_variation;
        new_particle.lifespan += lifetime_variation;

        v3 velocity_variation = {
            ((float)(rand() % 1000) / 1000.0f - 0.5f) * emitter->velocity_variation.x,
            ((float)(rand() % 1000) / 1000.0f - 0.5f) * emitter->velocity_variation.y,
            ((float)(rand() % 1000) / 1000.0f - 0.5f) * emitter->velocity_variation.z
        };
        new_particle.initial_velocity = v3_add(new_particle.initial_velocity, velocity_variation);
        
        new_particle.prev_position = v3_sub(
            new_particle.transform.position,
            v3_scale(new_particle.initial_velocity, dt_f));
        

        if(new_particle.light.intensity > 0.0f) {
            new_particle.light.position = new_particle.transform.position;
            new_particle.light.radius = 2.0f;
            u32 light_index = light_add(new_particle.light);            
            new_particle.light_index = light_index;
        } else {
            new_particle.light_index = PARTICLE_LIGHT_NONE;
        }

        emitter->particles[emitter->num_particles++] = new_particle;        
    }
}

void particle_emitter_draw(ParticleEmitter *emitter, m4 view_matrix, m4 projection_matrix)
{    
    for (u32 i = 0; i < emitter->num_particles; i++)
    {

        Particle p = emitter->particles[i];

        GLint program = 0;
        glGetIntegerv(GL_CURRENT_PROGRAM, &program);

        GLint model_loc = glGetUniformLocation(program, "uModel");
        GLint view_loc = glGetUniformLocation(program, "uView");
        GLint proj_loc = glGetUniformLocation(program, "uProjection");

        m4 model_matrix = m4_from_transform(p.transform);

        glUniformMatrix4fv(view_loc, 1, GL_FALSE, &view_matrix.m[0][0]);
        glUniformMatrix4fv(proj_loc, 1, GL_FALSE, &projection_matrix.m[0][0]);
        glUniformMatrix4fv(model_loc, 1, GL_FALSE, &model_matrix.m[0][0]);

        GLint albedoRGBLoc = glGetUniformLocation(program, "uMaterial.albedoRGB");
        glUniform3f(albedoRGBLoc,
                    p.material.diffuse.color.x,
                    p.material.diffuse.color.y,
                    p.material.diffuse.color.z);
        
        GLint emissivityLoc = glGetUniformLocation(program, "uMaterial.emissivity");
        glUniform3f(emissivityLoc,
                    p.material.emissive.x,
                    p.material.emissive.y,
                    p.material.emissive.z);

        glBindVertexArray(p.mesh->vao);
        glDrawElements(GL_TRIANGLES, p.mesh->index_count, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
}

void particle_emitter_remove_particle(ParticleEmitter *emitter, u32 index)
{
    if (index >= emitter->num_particles)
        return;

    // remove associated light if any
    Particle *p = &emitter->particles[index];
    if(p->light_index != PARTICLE_LIGHT_NONE && p->light_index < num_lights) {
        u32 removed_idx = p->light_index;
        u32 last_idx = num_lights > 0 ? (num_lights - 1) : 0;
        if (light_remove(removed_idx) && removed_idx != last_idx)
        {
            particle_patch_light_indices(last_idx, removed_idx);
        }
    } else {
        p->light_index = PARTICLE_LIGHT_NONE;
    }
    
    emitter->particles[index] = emitter->particles[emitter->num_particles - 1];
    emitter->num_particles--;
}

u64 particle_total_count(void)
{
    u64 total = 0;
    for (u32 e = 0; e < num_particle_emitters; e++)
    {
        total += PARTICLE_EMITTERS[e].num_particles;
    }
    return total;
}

void particle_emitters_clear(void)
{
    for (u32 e = 0; e < num_particle_emitters; e++)
    {
        ParticleEmitter *emitter = &PARTICLE_EMITTERS[e];
        while (emitter->num_particles > 0)
        {
            particle_emitter_remove_particle(emitter, emitter->num_particles - 1);
        }
    }
    num_particle_emitters = 0;
}
