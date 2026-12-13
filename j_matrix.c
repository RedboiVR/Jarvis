#include "j_matrix.h"
#include <math.h>

void j_vector_add(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    JARVIS_VECTOR result,
    size_t count
){
    for (size_t i=0; i<count; i++){
        result[i] = a[i] + b[i];
    }
}

void j_vector_sub(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    JARVIS_VECTOR result,
    size_t count
){
    for (size_t i=0; i<count; i++){
        result[i] = a[i] - b[i];
    }
}

void j_vector_mul(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    JARVIS_VECTOR result,
    size_t count
){
    for (size_t i=0; i<count; i++){
        result[i] = a[i] * b[i];
    }
}

JARVIS_RETURN_STATUS j_vector_div(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    JARVIS_VECTOR result,
    size_t count
){
    for (size_t i=0; i<count; i++){
        if (b[i] == 0.0f) {
            for (size_t x=0; x<i; x++){
                result[x] = 0.0f;
            }
            return Failure;
        }
        result[i] = a[i] / b[i];
    }

    return Successful;
}

float j_vector_dot(
    JARVIS_VECTOR a,
    JARVIS_VECTOR b,

    size_t count
){
    float dot = 0.0f;
    for (size_t i=0; i<count; i++){
        dot += (a[i] * b[i]);
    }
    return dot;
}

float j_vector_sum(
    JARVIS_VECTOR a,

    size_t count
){
    float x = 0.0f;
    for (size_t i=0; i<count; i++){
        x += a[i];
    }
    return x;
}

float j_vector_mag(
    JARVIS_VECTOR a,
    
    size_t count
){
    float mag = 0.0f;

    for (size_t i=0; i<count; i++){
        mag += a[i] * a[i];
    }

    return sqrtf(mag);
}

void j_vector_scale(
    JARVIS_VECTOR a,
    float scalar,

    JARVIS_VECTOR result,
    size_t count
){
    for (size_t i=0; i<count; i++) {
        result[i] = a[i] * scalar;
    }
}

JARVIS_RETURN_STATUS j_vector_norm(
    JARVIS_VECTOR a,
    
    JARVIS_VECTOR result,
    size_t count
){
    float mag = j_vector_mag(a, count);
    if (mag == 0.0f) return Failure;

    for (size_t i=0; i<count; i++){
        result[i] = a[i] / mag;
    }
    return Successful;
}