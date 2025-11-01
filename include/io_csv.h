#ifndef IO_CSV_H
#define IO_CSV_H

#include <stddef.h>

// Lê um CSV de floats por linha.
// Retorna um vetor de ponteiros (cada linha -> float[dims]).
// num_vectors: número de linhas lidas
// num_dims: número de colunas por linha (deduzido da primeira linha)
// Retorna NULL em erro.
float** read_csv(const char* filename, int* num_vectors, int* num_dims);

void free_csv(float** data, int num_vectors);

#endif // IO_CSV_H


