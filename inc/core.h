#pragma once

#include "types.h"
#include "geometry.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <malloc.h>
#include <assert.h>
#include <memory.h>
#include <math.h>

#define GLFW_INCLUDE_NONE
#include <glad.h>
#include <GLFW/glfw3.h>

#define ASSERT_NO_GL_ERROR() \
    { \
        GLenum err = glGetError(); \
        if (err != GL_NO_ERROR) { \
            fprintf(stderr, "OpenGL error: %d, at %s:%d\n", err, __FILE__, __LINE__); \
        } \
    }

#define ASSERT_NOT_NULL(ptr) assert((ptr) != NULL && "Pointer must not be NULL")