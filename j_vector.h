#ifndef MATRIX
#define MATRIX

#include "j_status.h"
#include <stddef.h>

typedef float* JARVIS_VECTOR;

void j_vector_add(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    JARVIS_VECTOR result,
    size_t count
);

void j_vector_sub(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    JARVIS_VECTOR result,
    size_t count
);

void j_vector_mul(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    JARVIS_VECTOR result,
    size_t count
);

JARVIS_RETURN_STATUS j_vector_div(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    JARVIS_VECTOR result,
    size_t count
);

float j_vector_dot(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    size_t count
);

void j_vector_scale(
    JARVIS_VECTOR a,
    float scalar,

    JARVIS_VECTOR result,
    size_t count
);

float j_vector_sum(
    JARVIS_VECTOR a,

    size_t count
);

float j_vector_mag(
    JARVIS_VECTOR a,
    
    size_t count
);

JARVIS_RETURN_STATUS j_vector_norm(
    JARVIS_VECTOR a,
    
    JARVIS_VECTOR result,
    size_t count
);

#endif