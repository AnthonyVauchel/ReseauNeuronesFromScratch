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

void mat_add(Matrix *out, Matrix *a, Matrix *b){
    //Vérifications que les 3 matrices font la même taille
    assert(a->rows == b->rows && a->columns == b->columns);
    assert(out->rows == a->rows && out->columns == a->columns);

    for (size_t i = 0; i < a->rows; i++){
        for (size_t j = 0; j < a->columns; j++){
            //out[i][j] = a[i][j] + b[i][j]
            mat_set(out, i, j, mat_get(a, i, j) + mat_get(b, i, j));
        } 
    }
}

void mat_mult(Matrix *out, Matrix *a, Matrix *b){
    //Vérifications que les matrices aient les bonnes tailles
    assert(a->columns == b->rows);
    assert(out->rows == a->rows && out->columns == b->columns);

    for (size_t i = 0; i < a->rows; i++){
        for (size_t j = 0; j < b->columns; j++){
            //out[i][j] = somme des a[i][k] * b[k][j]
            double sum = 0;
            for (size_t k = 0; k < a->columns; k++){
                sum += mat_get(a, i, k) * mat_get(b, k, j);
            }
            mat_set(out, i, j, sum);
        } 
    }
}