#include <stddef.h>
#ifdef USE_SSE2
#include <xmmintrin.h>  // SSE
#endif
#include "../include/normalize.h"

void normalize_sse(float* features, int length) {
#ifdef USE_SSE2
    if (!features || length <= 0) return;
    __m128 acc = _mm_setzero_ps();
    int i = 0;
    for (; i + 4 <= length; i += 4) {
        __m128 v = _mm_loadu_ps(features + i);
        __m128 sq = _mm_mul_ps(v, v);
        acc = _mm_add_ps(acc, sq);
    }
    float tmp[4];
    _mm_storeu_ps(tmp, acc);
    float sum = tmp[0] + tmp[1] + tmp[2] + tmp[3];
    for (; i < length; i++) {
        float x = features[i];
        sum += x * x;
    }
    if (sum <= 0.0f) return;
    __m128 sum_ss = _mm_set_ss(sum);
    __m128 inv = _mm_rsqrt_ss(sum_ss);
    // Newton-Raphson refinement: inv = inv * (1.5 - 0.5*sum*inv*inv)
    __m128 half = _mm_set_ss(0.5f);
    __m128 three_halfs = _mm_set_ss(1.5f);
    __m128 inv_sq = _mm_mul_ss(inv, inv);
    __m128 term = _mm_mul_ss(_mm_mul_ss(half, sum_ss), inv_sq);
    inv = _mm_mul_ss(inv, _mm_sub_ss(three_halfs, term));
    // Broadcast inv across 4 lanes
    inv = _mm_shuffle_ps(inv, inv, 0x00);
    int j = 0;
    for (; j + 4 <= length; j += 4) {
        __m128 v = _mm_loadu_ps(features + j);
        v = _mm_mul_ps(v, inv);
        _mm_storeu_ps(features + j, v);
    }
    for (; j < length; j++) {
        features[j] *= ((float*)&inv)[0];
    }
#else
    normalize_scalar(features, length);
#endif
}


