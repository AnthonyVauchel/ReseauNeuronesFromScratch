#include "activation.h"
#include "layer.h"
#include "matrix.h"
#include "loss.h"

int main(){
    // 2 -> 4 -> 1
    Layer *layer1 = layer_create(2, 4, sigmoid, sigmoid_prime);
    Layer *layer2 = layer_create(4, 1, sigmoid, sigmoid_prime);

    int entries[4][2] = {{0, 0}, {0, 1}, {1, 1}, {1, 0}};
    int results[4] = {0, 1, 0, 1};

    double total_loss = 0;
    for (size_t i = 0; i < 4; i++){
        Matrix *matrix = mat_create(2, 1);
        mat_set(matrix, 0, 0, entries[i][0]);
        mat_set(matrix, 1, 0, entries[i][1]);
        layer_forward(layer1, matrix);
        layer_forward(layer2, layer1->output);
        double prediction = mat_get(layer2->output, 0, 0);
        total_loss += binary_cross_entropy_loss(prediction, results[i]);
        printf("Entrée : %i et %i\nAttendu : %i\nPrediction : %f\n", entries[i][0], entries[i][1], results[i], prediction);

        mat_free(matrix);
    }
    printf("Loss moyenne = %f\n", total_loss/4);

    layer_free(layer1);
    layer_free(layer2);
    return 0;
}