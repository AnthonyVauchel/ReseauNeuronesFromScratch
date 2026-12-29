#include "matrix.h"

double carre(double x){
    return x * x;
}

int main(){
    //Créer
    Matrix *m = mat_create(2, 3);

    //Remplir
    long val = 0;
    for (size_t i = 0; i < m->rows; i++)
    {
        for (size_t j = 0; j < m->columns; j++)
        {
            mat_set(m, i, j, val);
            val++;
        }
    }

    //Get
    printf("%f\n", mat_get(m, 1, 2));

    //Print
    mat_print(m);

    //Free
    mat_free(m);

    //Addition
    Matrix *add = mat_create(2, 2);
    Matrix *a = mat_create(2, 2);
    Matrix *b = mat_create(2, 2);

    val = 0;
    for (size_t i = 0; i < a->rows; i++)
    {
        for (size_t j = 0; j < a->columns; j++)
        {
            mat_set(a, i, j, val);
            mat_set(b, i, j, val);
            val++;
        }
    }

    mat_add(add, a, b);
    mat_print(add);
    mat_free(add);
    mat_free(a);
    mat_free(b);

    //Multiplication
    Matrix *mult = mat_create(2, 2);
    a = mat_create(2, 3);
    b = mat_create(3, 2);
    
    val = 1;
    for (size_t i = 0; i < a->rows; i++)
    {
        for (size_t j = 0; j < a->columns; j++)
        {
            mat_set(a, i, j, val);
            val++;
        }
    }

    val = 7;
    for (size_t i = 0; i < b->rows; i++)
    {
        for (size_t j = 0; j < b->columns; j++)
        {
            mat_set(b, i, j, val);
            val++;
        }
    }

    mat_mult(mult, a, b);
    mat_print(mult);
    mat_free(mult);
    mat_free(a);
    mat_free(b);

    //Application de fonction
    Matrix *apply = mat_create(2, 3);
    Matrix *matrix = mat_create(2, 3);

    val = 0;
    for (size_t i = 0; i < matrix->rows; i++)
    {
        for (size_t j = 0; j < matrix->columns; j++)
        {
            mat_set(matrix, i, j, val);
            val++;
        }
    }

    mat_apply(apply, matrix, carre);
    mat_print(apply);
    mat_free(apply);
    mat_free(matrix);

    //Random
    Matrix *random = mat_create(5, 5);
    mat_randomize(random, 2);

    mat_print(random);
    mat_free(random);

    //Hadamard et scale
    Matrix *h = mat_create(2, 2);
    Matrix *ha = mat_create(2, 2);
    Matrix *hb = mat_create(2, 2);
    for (size_t k = 0; k < 4; k++){
        ha->data[k] = k + 1;
        hb->data[k] = k + 5;
    }
    printf("Multiplication hadamard\n");
    mat_hadamard_mult(h, ha, hb);
    mat_print(h);

    printf("Multiplication par une valeur\n");
    mat_scale(h, ha, 2);
    mat_print(h);

    mat_free(h);
    mat_free(ha);
    mat_free(hb);

    //Transpose
    Matrix *t = mat_create(2, 3);
    Matrix *transpose = mat_create(3, 2);

    val = 0;
    for (size_t i = 0; i < t->rows; i++)
    {
        for (size_t j = 0; j < t->columns; j++)
        {
            mat_set(t, i, j, val);
            val++;
        }
    }

    printf("Transposée\n");
    mat_transpose(transpose, t);
    mat_print(transpose);
    assert(mat_get(transpose, 0, 1) == 3);
    assert(mat_get(transpose, 2, 0) == 2);
    mat_free(t);
    mat_free(transpose);

    //Softmax
    Matrix *soft_in = mat_create(3, 1);
    Matrix *soft_out = mat_create(3, 1);
    mat_set(soft_in, 0, 0, 1);
    mat_set(soft_in, 1, 0, 2);
    mat_set(soft_in, 2, 0, 3);

    printf("Softmax\n");
    mat_softmax(soft_out, soft_in);
    mat_print(soft_out); //Doit donner : 0.090031, 0.244728, 0.665241
    
    return 0;
}