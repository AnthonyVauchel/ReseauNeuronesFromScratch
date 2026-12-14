#include "matrix.h"

Matrix *mat_create(size_t rows, size_t cols){
    Matrix *new = malloc(sizeof(Matrix));
    if (!new){
        return NULL;
    }

    new->data = calloc(rows*cols, sizeof(long));
    if (!new->data){
        free(new);
        return NULL;
    }

    new->rows = rows;
    new->columns = cols;
    return new;
}

void mat_free(Matrix *to_free){
    if (to_free){
        free(to_free->data);
        free(to_free);
    }
}

double mat_get(Matrix *mat, size_t row, size_t col){
    //ligne * nb de colonnes + colonne voulue
    return mat->data[row * mat->columns + col];
}

void mat_set(Matrix *mat, size_t row, size_t col, double to_set){
    mat->data[row * mat->columns + col] = to_set;
}

void mat_print(Matrix *to_print){
    for (size_t i = 0; i < to_print->rows; i++){
        for (size_t j = 0; j < to_print->columns; j++){
            printf("%f ", mat_get(to_print, i, j));
        } 
        printf("\n");
    }
}