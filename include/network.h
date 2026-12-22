#ifndef NETWORK_H
#define NETWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "layer.h"

typedef struct{
    Layer **layers;
    size_t layers_count;
} Network;

Network *network_create(size_t *sizes, size_t count);
void network_free(Network *to_free);
Matrix *network_forward(Network *network, Matrix *input);
void network_train(Network *network, Matrix *input, Matrix *expected, double learning_rate);

#endif