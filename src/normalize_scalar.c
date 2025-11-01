#include <math.h>
#include <stddef.h>
#include "../include/normalize.h"

void normalize_scalar(float* features, int length) {
    if (!features || length <= 0) return;

    float sum = 0.0f;
    for (int i = 0; i < length; i++) {
        sum += features[i] * features[i];
    }
    if (sum <= 0.0f) {
        return;
    }
    float inv_sqrt = 1.0f / sqrtf(sum);
    for (int i = 0; i < length; i++) {
        features[i] *= inv_sqrt;
    }
}


