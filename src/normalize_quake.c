#include <math.h>
#include <stdint.h>
#include "../include/normalize.h"

#ifndef QUAKENR_ITERS
#define QUAKENR_ITERS 1
#endif

static inline float q_rsqrt(float number) {
    // Quake III fast inverse square root with optional NR refinement
    union { float f; uint32_t i; } conv;
    conv.f = number;
    conv.i = 0x5f3759dfu - (conv.i >> 1);
    float y = conv.f;
    // One Newton-Raphson iteration: y = y * (1.5 - 0.5*x*y*y)
    y = y * (1.5f - 0.5f * number * y * y);
#if QUAKENR_ITERS >= 2
    y = y * (1.5f - 0.5f * number * y * y);
#endif
    return y;
}

void normalize_quake(float* features, int length) {
    if (!features || length <= 0) return;
    float sum = 0.0f;
    for (int i = 0; i < length; i++) {
        sum += features[i] * features[i];
    }
    if (sum <= 0.0f) return;
    float inv_sqrt = q_rsqrt(sum);
    for (int i = 0; i < length; i++) {
        features[i] *= inv_sqrt;
    }
}


