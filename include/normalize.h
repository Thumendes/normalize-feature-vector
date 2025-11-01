#ifndef NORMALIZE_H
#define NORMALIZE_H

#include <stddef.h>

typedef void (*normalize_fn)(float* data, int length);

// Baseline scalar implementation
void normalize_scalar(float* features, int length);

// Quake III fast inverse sqrt + Newton-Raphson
void normalize_quake(float* features, int length);

// SIMD implementations (compiled conditionally)
void normalize_sse(float* features, int length);
void normalize_avx(float* features, int length);
void normalize_neon(float* features, int length);

// Optional: choose the best available implementation at runtime (provided later)
normalize_fn get_best_available_impl(void);

#endif // NORMALIZE_H


