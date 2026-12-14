#include <stdio.h>
#include <stdlib.h>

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