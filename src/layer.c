#include "layer.h"
#include "activation.h"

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

    if (activation == relu){
        //Initialisation He
        mat_randomize(layer->weights, sqrt(2.0 / inputs_count));
    } else {
        //Initialisation de Glorot
        mat_randomize(layer->weights, sqrt(1.0 / inputs_count));
    }
    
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

    
    if (layer->activation == NULL){
        //Si layer = null alors c'est qu'on utilise softmax
        mat_softmax(layer->output, layer->pre_activation);
    } else {
        //output = activation(pre_activation)
        mat_apply(layer->output, layer->pre_activation, layer->activation);
    }
}

Matrix *layer_backward(Layer *layer, Matrix *input, Matrix *delta, double learning_rate){
    size_t neurons_out = layer->weights->rows;
    size_t neurons_in = layer->weights->columns;
    
    //grad_W = delta * transposition(input)
    Matrix *transposate_input = mat_create(1, neurons_in);
    mat_transpose(transposate_input, input);
    Matrix *grad_W = mat_create(neurons_out, neurons_in);
    mat_mult(grad_W, delta, transposate_input);

    //errors = delta * transposition(weights)
    Matrix *transposate_weights = mat_create(neurons_in, neurons_out);
    mat_transpose(transposate_weights, layer->weights);
    Matrix *errors = mat_create(neurons_in, 1);
    mat_mult(errors, transposate_weights, delta);

    //weights = weights - learning_rate * grad_W
    mat_scale(grad_W, grad_W, learning_rate);
    mat_sub(layer->weights, layer->weights, grad_W);

    //bias = bias - learning_rate * delta
    Matrix *tmp = mat_create(neurons_out, 1);
    mat_scale(tmp, delta, learning_rate);
    mat_sub(layer->bias, layer->bias, tmp);

    //Nettoyage
    mat_free(transposate_input);
    mat_free(transposate_weights);
    mat_free(tmp);
    mat_free(grad_W);

    return errors;
}