#include "layer.h"

Layer *layer_create(size_t inputs_count, size_t neurons_count, double (*activation)(double), double(*activation_prime)(double)){
    Layer *layer = calloc(1, sizeof(Layer));
    if (!layer){
        return NULL;
    }

    //Initialisation des matrices du layer
    layer->weights = mat_create(neurons_count, inputs_count);
    layer->bias = mat_create(neurons_count, 1);
    layer->pre_activation = mat_create(neurons_count, 1);
    layer->output = mat_create(neurons_count, 1);

    //Initialisation des fonctions d'activation du layer
    layer->activation = activation;
    layer->activation_prime = activation_prime;

    //Initialisation de Glorot
    mat_randomize(layer->weights, sqrt(1.0 / inputs_count));

    return layer;
}

void layer_free(Layer *to_free){
    if (!to_free){
        return;
    }
    mat_free(to_free->weights);
    mat_free(to_free->bias);
    mat_free(to_free->pre_activation);
    mat_free(to_free->output);
    free(to_free);
}

void layer_forward(Layer *layer, Matrix *input){
    //pre_activation = weights * input + bias
    mat_mult(layer->pre_activation, layer->weights, input);
    mat_add(layer->pre_activation, layer->pre_activation, layer->bias);

    //output = activation(pre_activation)
    mat_apply(layer->output, layer->pre_activation, layer->activation);
}