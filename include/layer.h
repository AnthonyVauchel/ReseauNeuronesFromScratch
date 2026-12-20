#ifndef LAYER_H
#define LAYER_H

#include "matrix.h"

typedef struct{
    Matrix *weights;
    Matrix *bias;
    Matrix *pre_activation;
    Matrix *output;
    double (*activation)(double);
    double (*activation_prime)(double);
} Layer;

Layer *layer_create(size_t neurons_layer_count, size_t neurons_entries_count, double (*activation)(double), double(*activation_prime)(double));
void layer_free(Layer *to_free);
void layer_forward(Layer *layer, Matrix *input);
Matrix *layer_backward(Layer *layer, Matrix *input, Matrix *delta, double learning_rate);

#endif
