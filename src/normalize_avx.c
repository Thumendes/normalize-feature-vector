#include <stddef.h>
#include <math.h>
#ifdef USE_AVX2
#include <immintrin.h> // AVX/AVX2
#endif
#include "../include/normalize.h"

void normalize_avx(float* features, int length) {
#ifdef USE_AVX2
    if (!features || length <= 0) return;
    __m256 acc = _mm256_setzero_ps();
    int i = 0;
    for (; i + 8 <= length; i += 8) {
        __m256 v = _mm256_loadu_ps(features + i);
        __m256 sq = _mm256_mul_ps(v, v);
        acc = _mm256_add_ps(acc, sq);
    }
    float tmp[8];
    _mm256_storeu_ps(tmp, acc);
    float sum = tmp[0] + tmp[1] + tmp[2] + tmp[3] + tmp[4] + tmp[5] + tmp[6] + tmp[7];
    for (; i < length; i++) {
        float x = features[i];
        sum += x * x;
    }
    if (sum <= 0.0f) return;
    float inv = 1.0f / sqrtf(sum); // precise scalar fallback for inverse sqrt
    __m256 inv_b = _mm256_set1_ps(inv);
    int j = 0;
    for (; j + 8 <= length; j += 8) {
        __m256 v = _mm256_loadu_ps(features + j);
        v = _mm256_mul_ps(v, inv_b);
        _mm256_storeu_ps(features + j, v);
    }
    for (; j < length; j++) {
        features[j] *= inv;
    }
#else
    normalize_scalar(features, length);
#endif
}


