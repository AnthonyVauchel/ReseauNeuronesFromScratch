#include "activation.h"
#include "layer.h"
#include "matrix.h"
#include "loss.h"
#include "network.h"

int main(){
    size_t sizes[] = {2, 4, 1};
    Network *network = network_create(sizes, 3);

    int entries[4][2] = {{0, 0}, {0, 1}, {1, 1}, {1, 0}};
    int results[4] = {0, 1, 0, 1};

    double total_loss;
    double learning_rate = 0.5;

    //-----ENTRAINEMENT-----
    for (size_t epoch = 0; epoch < 10000; epoch++){
        total_loss = 0;
        for (size_t i = 0; i < 4; i++){

            //Exemple i sous forme de matrice
            Matrix *entry = mat_create(2, 1);
            mat_set(entry, 0, 0, entries[i][0]);
            mat_set(entry, 1, 0, entries[i][1]);

            //Résultat attendu
            Matrix *result = mat_create(1, 1);
            mat_set(result, 0, 0, results[i]);

            //Entrainement et calcul de la loss
            network_train(network, entry, result, learning_rate);
            double prediction = mat_get(network->layers[network->layers_count - 1]->output, 0, 0);
            total_loss += binary_cross_entropy_loss(prediction, results[i]);

            mat_free(entry);
            mat_free(result);
        }

        if (epoch % 1000 == 0){
            printf("Epoch %zu : loss = %f\n", epoch, total_loss / 4);
        }
    }

    //-----PREDICTIONS-----
    for (size_t i = 0; i < 4; i++){
        Matrix *entry = mat_create(2, 1);
        mat_set(entry, 0, 0, entries[i][0]);
        mat_set(entry, 1, 0, entries[i][1]);

        Matrix *output = network_forward(network, entry);
        printf("Entrée : %i et %i\nAttendu : %i\nPrediction : %f\n", entries[i][0], entries[i][1], results[i], mat_get(output, 0, 0));

        mat_free(entry);
    }

    network_free(network);
    return 0;
}