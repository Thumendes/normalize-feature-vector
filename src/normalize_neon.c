#include <stddef.h>
#include <math.h>
#include "../include/normalize.h"

#ifdef USE_NEON
#include <arm_neon.h>
#endif

void normalize_neon(float* features, int length) {
#ifdef USE_NEON
    if (!features || length <= 0) return;
    float32x4_t acc = vdupq_n_f32(0.0f);
    int i = 0;
    for (; i + 4 <= length; i += 4) {
        float32x4_t v = vld1q_f32(features + i);
        float32x4_t sq = vmulq_f32(v, v);
        acc = vaddq_f32(acc, sq);
    }
#if defined(__aarch64__)
    float sum = vaddvq_f32(acc);
#else
    float tmp[4];
    vst1q_f32(tmp, acc);
    float sum = tmp[0] + tmp[1] + tmp[2] + tmp[3];
#endif
    for (; i < length; i++) {
        float x = features[i];
        sum += x * x;
    }
    if (sum <= 0.0f) return;

    // Compute inverse sqrt via NEON estimate + one NR iteration
    float32x4_t s = vdupq_n_f32(sum);
    float32x4_t y = vrsqrteq_f32(s);
    // y = y * (3 - s*y*y) / 2
    float32x4_t y2 = vmulq_f32(y, y);
    float32x4_t three = vdupq_n_f32(3.0f);
    float32x4_t half = vdupq_n_f32(0.5f);
    y = vmulq_f32(y, vmulq_f32(vsubq_f32(three, vmulq_f32(s, y2)), half));
    float inv = vgetq_lane_f32(y, 0);

    float32x4_t inv_b = vdupq_n_f32(inv);
    int j = 0;
    for (; j + 4 <= length; j += 4) {
        float32x4_t v = vld1q_f32(features + j);
        v = vmulq_f32(v, inv_b);
        vst1q_f32(features + j, v);
    }
    for (; j < length; j++) {
        features[j] *= inv;
    }
#else
    normalize_scalar(features, length);
#endif
}


