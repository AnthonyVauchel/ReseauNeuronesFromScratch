#include "matrix.h"

Matrix *mat_create(size_t rows, size_t cols){
    Matrix *new = malloc(sizeof(Matrix));
    if (!new){
        return NULL;
    }

    new->data = calloc(rows*cols, sizeof(double));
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

void mat_sub(Matrix *out, Matrix *a, Matrix *b){
    //Vérifications que les 3 matrices font la même taille
    assert(a->rows == b->rows && a->columns == b->columns);
    assert(out->rows == a->rows && out->columns == a->columns);

    for (size_t i = 0; i < a->rows; i++){
        for (size_t j = 0; j < a->columns; j++){
            //out[i][j] = a[i][j] - b[i][j]
            mat_set(out, i, j, mat_get(a, i, j) - mat_get(b, i, j));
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

void mat_hadamard_mult(Matrix *out, Matrix *a, Matrix *b){
    //Vérifications que les 3 matrices font la même taille
    assert(a->rows == b->rows && a->columns == b->columns);
    assert(out->rows == a->rows && out->columns == a->columns);

    for (size_t i = 0; i < a->rows; i++){
        for (size_t j = 0; j < a->columns; j++){
            //out[i][j] = a[i][j] * b[i][j]
            mat_set(out, i, j, mat_get(a, i, j) * mat_get(b, i, j));
        } 
    }
}

void mat_scale(Matrix *out, Matrix *a, double value){
    //Vérifications que les 2 matrices font la même taille
    assert(out->rows == a->rows && out->columns == a->columns);

    for (size_t i = 0; i < a->rows; i++){
        for (size_t j = 0; j < a->columns; j++){
            //out[i][j] = a[i][j] * value
            mat_set(out, i, j, mat_get(a, i, j) * value);
        } 
    }
}

void mat_apply(Matrix *out, Matrix *matrix, double (*f)(double)){
    //Vérification que les deux matrices font la même taille
    assert(out->rows == matrix->rows && out->columns == matrix->columns);

    for (size_t i = 0; i < matrix->rows; i++){
        for (size_t j = 0; j < matrix->columns; j++){
            //out[i][j] = f(matrix[i][j])
            mat_set(out, i, j, f(mat_get(matrix, i, j)));
        } 
    }
}

double rand_normal(){
    double u1 = (rand() + 1.0) / (RAND_MAX + 1.0);
    double u2 = (rand() + 1.0) / (RAND_MAX + 1.0);
    return sqrt(-2 * log(u1)) * cos(2 * PI * u2);
}

void mat_randomize(Matrix *to_randomize, double std){
    for (size_t i = 0; i < to_randomize->rows; i++){
        for (size_t j = 0; j < to_randomize->columns; j++){
            mat_set(to_randomize, i, j, rand_normal() * std);
        } 
    }
}

void mat_transpose(Matrix *out, Matrix *m){
    for (size_t i = 0; i < m->rows; i++){   
        for (size_t j = 0; j < m->columns; j++){
            //out[j][i] = m[i][j]
            mat_set(out, j, i, mat_get(m, i, j));
        } 
    }
}

void mat_softmax(Matrix *out, Matrix *in){
    //Vérifications que les 2 matrices font la même taille
    assert(out->rows == in->rows && out->columns == in->columns);

    //On trouve la valeur max de in
    double max = mat_get(in, 0, 0);
    double current;
    for (size_t i = 0; i < in->rows; i++){
        for (size_t j = 1; j < in->columns; j++){
            current = mat_get(in, i, j);
            if (current > max){
                max = current;
            }
        }
    }

    //out[i][j] = exp(in[i][j] - max)
    for (size_t i = 0; i < out->rows; i++){
        for (size_t j = 0; j < out->columns; j++){
            mat_set(out, i, j, exp(mat_get(in, i, j) - max));
        }
    }

    //Calcul de la somme de l'ensemble des valeurs de out
    double sum = 0;
    for (size_t i = 0; i < out->rows; i++){
        for (size_t j = 0; j < out->columns; j++){
            sum += mat_get(out, i, j);
        }
    }

    //out[i][j] = out[i][j] / sum
    for (size_t i = 0; i < out->rows; i++){
        for (size_t j = 0; j < out->columns; j++){
            mat_set(out, i, j, mat_get(out, i, j) / sum);
        }
    }
}