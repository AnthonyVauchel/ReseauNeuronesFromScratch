#ifndef MATRIX_H
#define MATRIX_H

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct{
    size_t rows;
    size_t columns;
    double *data;
} Matrix;

Matrix *mat_create(size_t rows, size_t cols);
void mat_free(Matrix *to_free);
double mat_get(Matrix *mat, size_t row, size_t col);
void mat_set(Matrix *mat, size_t row, size_t col, double to_set);
void mat_print(Matrix *to_print);
void mat_add(Matrix *out, Matrix *a, Matrix *b);
void mat_sub(Matrix *out, Matrix *a, Matrix *b);
void mat_mult(Matrix *out, Matrix *a, Matrix *b);
void mat_hadamard_mult(Matrix *out, Matrix *a, Matrix *b);
void mat_scale(Matrix *out, Matrix *a, double value);
void mat_apply(Matrix *out, Matrix *matrix, double (*f)(double));
double rand_normal();
void mat_randomize(Matrix *to_randomize, double std);
void mat_transpose(Matrix *out, Matrix *m);
void mat_softmax(Matrix *out, Matrix *in);

#endif