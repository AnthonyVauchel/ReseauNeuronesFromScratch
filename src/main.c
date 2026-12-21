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

    double total_loss;
    double learning_rate = 0.5;

    //-----ENTRAINEMENT-----
    for (size_t epoch = 0; epoch < 10000; epoch++){
        total_loss = 0;
        for (size_t i = 0; i < 4; i++){
            //Exemple i sous forme de matrice
            Matrix *matrix = mat_create(2, 1);
            mat_set(matrix, 0, 0, entries[i][0]);
            mat_set(matrix, 1, 0, entries[i][1]);

            //Entrée -> couche1 -> couche2
            layer_forward(layer1, matrix);
            layer_forward(layer2, layer1->output);

            //Loss de l'exemple
            double prediction = mat_get(layer2->output, 0, 0);
            total_loss += binary_cross_entropy_loss(prediction, results[i]);

            //Backward couche2, delta2 = prediction - attendu
            Matrix *delta2 = mat_create(1, 1);
            mat_set(delta2, 0, 0, prediction - results[i]);
            Matrix *errors1 = layer_backward(layer2, layer1->output, delta2, learning_rate);

            //Backward couche1, delta1 = errors1 * sigmoid'(pre_activation)
            Matrix *deriv = mat_create(4, 1);
            mat_apply(deriv, layer1->pre_activation, sigmoid_prime);
            Matrix *delta1 = mat_create(4, 1);
            mat_hadamard_mult(delta1, errors1, deriv);
            Matrix *errors0 = layer_backward(layer1, matrix, delta1, learning_rate);

            //Nettoyage
            mat_free(matrix);
            mat_free(delta2);
            mat_free(errors1);
            mat_free(deriv);
            mat_free(delta1);
            mat_free(errors0);
        }
        if (epoch % 1000 == 0){
            printf("Epoch %zu : loss = %f\n", epoch, total_loss / 4);
        }
    }

    //Prédictions après entraînement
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

    layer_free(layer1);
    layer_free(layer2);
    return 0;
}