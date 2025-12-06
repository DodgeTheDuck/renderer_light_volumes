#pragma once
#include <stdio.h>
#include <stdlib.h>

#define RAISE_WARNING(msg) \
    do { \
        fprintf(stderr, "Warning: %s:%d: %s\n", __FILE__, __LINE__, msg); \
    } while(0)

#define RAISE_ERROR(msg) \
    do { \
        fprintf(stderr, "Error: %s:%d: %s\n", __FILE__, __LINE__, msg); \
        exit(EXIT_FAILURE); \
    } while(0)
