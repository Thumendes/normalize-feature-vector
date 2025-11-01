#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../include/io_csv.h"

static int parse_line_to_floats(const char* line, float** out_values, int* out_count) {
    const char* delims = ",;\t ";
    char* temp = strdup(line);
    if (!temp) return -1;
    int capacity = 16;
    int count = 0;
    float* values = (float*)malloc(sizeof(float) * capacity);
    if (!values) {
        free(temp);
        return -1;
    }
    char* saveptr = NULL;
    char* token = strtok_r(temp, delims, &saveptr);
    while (token) {
        if (count >= capacity) {
            capacity *= 2;
            float* new_values = (float*)realloc(values, sizeof(float) * capacity);
            if (!new_values) {
                free(values);
                free(temp);
                return -1;
            }
            values = new_values;
        }
        values[count++] = strtof(token, NULL);
        token = strtok_r(NULL, delims, &saveptr);
    }
    free(temp);
    if (count == 0) {
        free(values);
        return 1; // linha vazia ou inválida
    }
    *out_values = values;
    *out_count = count;
    return 0;
}

float** read_csv(const char* filename, int* num_vectors, int* num_dims) {
    *num_vectors = 0;
    *num_dims = 0;

    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("fopen");
        return NULL;
    }

    size_t capacity_rows = 1024;
    float** rows = (float**)malloc(sizeof(float*) * capacity_rows);
    if (!rows) {
        fclose(file);
        return NULL;
    }

    char* line = NULL;
    size_t n = 0;
    ssize_t len;

    while ((len = getline(&line, &n, file)) != -1) {
        if (len <= 1) continue; // pular linhas vazias
        float* values = NULL;
        int count = 0;
        int rc = parse_line_to_floats(line, &values, &count);
        if (rc == 1) {
            continue; // linha vazia
        } else if (rc != 0) {
            // erro de parsing
            free(line);
            fclose(file);
            for (int i = 0; i < *num_vectors; i++) free(rows[i]);
            free(rows);
            return NULL;
        }
        if (*num_dims == 0) {
            *num_dims = count;
        } else if (count != *num_dims) {
            fprintf(stderr, "Erro: número de colunas inconsistente (esperado %d, obtido %d)\n", *num_dims, count);
            free(values);
            continue;
        }
        if ((size_t)(*num_vectors) >= capacity_rows) {
            capacity_rows *= 2;
            float** new_rows = (float**)realloc(rows, sizeof(float*) * capacity_rows);
            if (!new_rows) {
                free(line);
                fclose(file);
                for (int i = 0; i < *num_vectors; i++) free(rows[i]);
                free(rows);
                return NULL;
            }
            rows = new_rows;
        }
        rows[*num_vectors] = values;
        (*num_vectors)++;
    }
    free(line);
    fclose(file);

    if (*num_vectors == 0 || *num_dims == 0) {
        for (int i = 0; i < *num_vectors; i++) free(rows[i]);
        free(rows);
        return NULL;
    }
    return rows;
}

void free_csv(float** data, int num_vectors) {
    if (!data) return;
    for (int i = 0; i < num_vectors; i++) free(data[i]);
    free(data);
}


