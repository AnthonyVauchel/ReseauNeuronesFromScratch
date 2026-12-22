#include "network.h"
#include "activation.h"

Network *network_create(size_t *sizes, size_t count){
    //Struct
    Network *new = calloc(1, sizeof(Network));

    new->layers_count = count - 1;

    //Tableau de layers
    new->layers = calloc(1, sizeof(Layer *));

    //Layers
    for (size_t i = 0; i < new->layers_count; i++){
        new->layers[i] = layer_create(sizes[i], sizes[i+1], sigmoid, sigmoid_prime);
    }
    return new;
}

void network_free(Network *to_free){
    if (!to_free){
        return;
    }

    for (size_t i = 0; i < to_free->layers_count; i++){
        layer_free(to_free->layers[i]);
    }
    free(to_free->layers);
    free(to_free);
}

Matrix *network_forward(Network *network, Matrix *input){
    Matrix *current = input;

    for (size_t i = 0; i < network->layers_count; i++){
        //forward de current avec le ieme layer
        layer_forward(network->layers[i], current);

        //current devient l'input du current précédent
        current = network->layers[i]->output;
    }

    return current;
}

void network_train(Network *network, Matrix *input, Matrix *expected, double learning_rate){
    Matrix *output = network_forward(network, input);

    //Delta de la dernière couche = output - expected
    Matrix *delta = mat_create(output->rows, 1);
    mat_sub(delta, output, expected);
    
    for (size_t i = network->layers_count; i > 0; i--){
        size_t k = i - 1; //Numéro de la couche
        Matrix *entry;

        //Vérification si on est à l'input du réseau
        if (k == 0){
            entry = input;
        } else {
            entry = network->layers[k - 1]->output;
        }

        //Corrige la couche k et récupère l'erreur pour la couche d'avant
        Matrix *errors = layer_backward(network->layers[k], entry, delta, learning_rate);

        if (k > 0){
            //Delta couche k-1 = errors * activation_prime(pre_activation de k-1)
            Matrix *deriv = mat_create(errors->rows, 1);
            mat_apply(deriv, network->layers[k - 1]->pre_activation, network->layers[k - 1]->activation_prime);
            Matrix *new_delta = mat_create(errors->rows, 1);
            mat_hadamard_mult(new_delta, errors, deriv);

            //Nettoyage
            mat_free(deriv);
            mat_free(delta);
            mat_free(errors);
            delta = new_delta;
        } else {
            mat_free(delta);
            mat_free(errors);
        }
    }
}