#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "../include/normalize.h"
#include "../include/io_csv.h"

static double now_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static void copy_dataset(float** dst, float** src, int num_vectors, int num_dims) {
    for (int i = 0; i < num_vectors; i++) {
        for (int j = 0; j < num_dims; j++) {
            dst[i][j] = src[i][j];
        }
    }
}

static float l2_norm(const float* v, int n) {
    float s = 0.0f;
    for (int i = 0; i < n; i++) s += v[i] * v[i];
    return sqrtf(s);
}

static normalize_fn impl_from_name(const char* name) {
    if (!name || strcmp(name, "auto") == 0) return get_best_available_impl();
    if (strcmp(name, "scalar") == 0) return &normalize_scalar;
    if (strcmp(name, "quake") == 0) return &normalize_quake;
    #ifdef USE_SSE2
    if (strcmp(name, "sse") == 0) return &normalize_sse;
    #endif
    #ifdef USE_AVX2
    if (strcmp(name, "avx") == 0) return &normalize_avx;
    #endif
    #ifdef USE_NEON
    if (strcmp(name, "neon") == 0) return &normalize_neon;
    #endif
    return get_best_available_impl();
}

static void print_usage(const char* prog) {
    printf("Uso: %s --file <csv> [--impl auto|scalar|quake|sse|avx|neon] [--repeat N] [--validate]\n", prog);
}

int main(int argc, char** argv) {
    const char* csv_path = NULL;
    const char* impl_name = "auto";
    int repeat = 5;
    int validate = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0 && i + 1 < argc) {
            csv_path = argv[++i];
        } else if (strcmp(argv[i], "--impl") == 0 && i + 1 < argc) {
            impl_name = argv[++i];
        } else if (strcmp(argv[i], "--repeat") == 0 && i + 1 < argc) {
            repeat = atoi(argv[++i]);
            if (repeat <= 0) repeat = 1;
        } else if (strcmp(argv[i], "--validate") == 0) {
            validate = 1;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }
    }

    if (!csv_path) {
        print_usage(argv[0]);
        return 1;
    }

    int num_vectors = 0, num_dims = 0;
    float** data = read_csv(csv_path, &num_vectors, &num_dims);
    if (!data) {
        fprintf(stderr, "Falha ao ler CSV: %s\n", csv_path);
        return 2;
    }

    float** work = (float**)malloc(sizeof(float*) * num_vectors);
    for (int i = 0; i < num_vectors; i++) work[i] = (float*)malloc(sizeof(float) * num_dims);

    normalize_fn impl = impl_from_name(impl_name);
    double best = 1e300, total = 0.0;

    for (int r = 0; r < repeat; r++) {
        copy_dataset(work, data, num_vectors, num_dims);
        double t0 = now_seconds();
        for (int i = 0; i < num_vectors; i++) {
            impl(work[i], num_dims);
        }
        double t1 = now_seconds();
        double dt = t1 - t0;
        if (dt < best) best = dt;
        total += dt;
    }

    double avg = total / repeat;
    double elems = (double)num_vectors * (double)num_dims;
    printf("Arquivo=%s Impl=%s Repeticoes=%d Vectors=%d Dims=%d ElapsedAvg=%.6f ElapsedBest=%.6f VectorsPerSec=%.2f ElemsPerSec=%.2f\n",
           csv_path, impl_name, repeat, num_vectors, num_dims, avg, best,
           (double)num_vectors / best, elems / best);

    if (validate) {
        int bad = 0;
        for (int i = 0; i < num_vectors; i++) {
            float n = l2_norm(work[i], num_dims);
            if (fabsf(n - 1.0f) > 1e-4f && n > 0.0f) {
                bad++;
            }
        }
        printf("Validacao: vetores com norma != 1 acima do threshold: %d\n", bad);
    }

    for (int i = 0; i < num_vectors; i++) free(work[i]);
    free(work);
    free_csv(data, num_vectors);
    return 0;
}


