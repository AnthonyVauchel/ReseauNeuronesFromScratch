#include "mnist.h"

int main(){
    //Chargement des images et des labels d'entraînement
    size_t images_count;
    size_t labels_count;
    Matrix **images = mnist_load_images("data/train-images-idx3-ubyte", &images_count);
    unsigned char *labels = mnist_load_labels("data/train-labels-idx1-ubyte", &labels_count);

    if (!images || !labels){
        printf("Erreur de chargement\n");
        return 1;
    }

    //Doit afficher 60000 pour les deux
    printf("Images : %zu\nLabels : %zu\n", images_count, labels_count);

    //Dessin de la première image : # si pixel > 0.5, espace sinon
    for (size_t k = 0; k < 784; k++){
        if (mat_get(images[0], k, 0) > 0.5){
            printf("#");
        } else {
            printf(" ");
        }
        //Retour à la ligne tous les 28 pixels
        if ((k + 1) % 28 == 0){
            printf("\n");
        }
    }

    //Doit afficher 5
    printf("Label : %d\n", labels[0]);

    mnist_free_images(images, images_count);
    free(labels);
    return 0;
}