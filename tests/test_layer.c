#include "layer.h"
#include "activation.h"

int main(){
    //W = [1 2]  b = [0]  x = [1]  ->  output = [0.952574]
    //    [3 4]      [1]      [1]               [0.999665]
    Layer *l = layer_create(2, 2, sigmoid, sigmoid_prime);
    //Weights
    mat_set(l->weights, 0, 0, 1);
    mat_set(l->weights, 0, 1, 2);
    mat_set(l->weights, 1, 0, 3);
    mat_set(l->weights, 1, 1, 4);

    //Bias
    mat_set(l->bias, 1, 0, 1);

    Matrix *x = mat_create(2, 1);
    mat_set(x, 0, 0, 1);
    mat_set(x, 1, 0, 1);

    layer_forward(l, x);
    mat_print(l->output);

    mat_free(x);
    layer_free(l);

    //Backward
    Layer *n = layer_create(1, 1, sigmoid, sigmoid_prime);
    mat_set(n->weights, 0, 0, 0.5);

    Matrix *input = mat_create(1, 1);
    mat_set(input, 0, 0, 1);

    layer_forward(n, input);

    Matrix *delta = mat_create(1, 1);
    mat_set(delta, 0, 0, mat_get(n->output, 0, 0) - 1);

    Matrix *errors = layer_backward(n, input, delta, 1.0);
    mat_print(n->weights);
    mat_print(n->bias);
    mat_print(errors);

    mat_free(input);
    mat_free(delta);
    mat_free(errors);
    layer_free(n);

    //Softmax forward
    Layer *s = layer_create(2, 3, NULL, NULL);

    //Poids
    mat_set(s->weights, 0, 0, 1);
    mat_set(s->weights, 0, 1, 0);
    mat_set(s->weights, 1, 0, 1);
    mat_set(s->weights, 1, 1, 1);
    mat_set(s->weights, 2, 0, 1);
    mat_set(s->weights, 2, 1, 2);

    Matrix *xs = mat_create(2, 1);
    mat_set(xs, 0, 0, 1);
    mat_set(xs, 1, 0, 1);

    printf("Forward softmax\n");
    layer_forward(s, xs);
    mat_print(s->pre_activation);
    mat_print(s->output);

    //La somme des sorties doit faire 1
    double sum = mat_get(s->output, 0, 0) + mat_get(s->output, 1, 0) + mat_get(s->output, 2, 0);
    printf("Somme : %f\n", sum);

    mat_free(xs);
    layer_free(s);

    return 0;
}