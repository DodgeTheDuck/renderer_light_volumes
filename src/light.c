#include "light.h"
#include <stdlib.h>
#include <string.h>

Light *LIGHTS = NULL;
u32 num_lights = 0;

static u32 light_capacity = 0;

static bool _ensure_light_capacity(u32 desired)
{
    if (desired <= light_capacity)
        return true;

    u32 new_capacity = light_capacity ? light_capacity * 2 : INITIAL_LIGHT_CAPACITY;
    while (new_capacity < desired)
    {
        new_capacity *= 2;
    }

    Light *new_buffer = realloc(LIGHTS, new_capacity * sizeof(Light));
    if (!new_buffer)
        return false;
    
    if (new_capacity > light_capacity)
    {
        memset(new_buffer + light_capacity, 0, (new_capacity - light_capacity) * sizeof(Light));
    }

    LIGHTS = new_buffer;
    light_capacity = new_capacity;
    return true;
}

u32 light_add(Light light)
{
    if (!_ensure_light_capacity(num_lights + 1))
        return (u32)-1;

    LIGHTS[num_lights++] = light;
    return num_lights - 1;
}

void light_update(u32 index, Light light)
{
    if (index >= num_lights)
        return;

    LIGHTS[index] = light;
}

bool light_remove(u32 index)
{
    if (index >= num_lights)
        return false;

    u32 last_index = num_lights - 1;
    if (index != last_index)
    {
        LIGHTS[index] = LIGHTS[last_index];
    }
    num_lights--;
    return true;
}

void light_clear(void)
{
    num_lights = 0;
    if (LIGHTS && light_capacity)
    {
        memset(LIGHTS, 0, light_capacity * sizeof(Light));
    }
}

void light_shutdown(void)
{
    free(LIGHTS);
    LIGHTS = NULL;
    num_lights = 0;
    light_capacity = 0;
}
