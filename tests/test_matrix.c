#include "matrix.h"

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
}