#include "../include/normalize.h"

normalize_fn get_best_available_impl(void) {
#if defined(USE_AVX2)
    return &normalize_avx;
#elif defined(USE_SSE2)
    return &normalize_sse;
#elif defined(USE_NEON)
    return &normalize_neon;
#else
    return &normalize_scalar;
#endif
}


