#include "mnist.h"

uint32_t read_uint32_be(FILE *file){
    unsigned char buffer[4];
    fread(buffer, 1, 4, file);

    //Décalage des caractères (big-endian)
    return ((uint32_t)buffer[0] << 24) | ((uint32_t)buffer[1] << 16) | ((uint32_t)buffer[2] << 8)  | (uint32_t)buffer[3];
}

Matrix **mnist_load_images(char *path, size_t *count){
    //Ouverture
    FILE *file = fopen(path, "rb");
    if (!file){
        return NULL;
    }

    //On lit le header
    uint32_t magic_number = read_uint32_be(file);
    if (magic_number != 2051){
        fclose(file);
        return NULL;
    }
    uint32_t images_count = read_uint32_be(file);
    uint32_t rows = read_uint32_be(file);
    uint32_t columns = read_uint32_be(file);

    *count = images_count;

    //Allocation du tableau de matrices
    Matrix **result = calloc(images_count, sizeof(Matrix *));
    if (!result){
        fclose(file);
        return NULL;
    }

    unsigned char buffer[rows * columns];

    //Pour chaque images
    for (size_t i = 0; i < *count; i++){
        //On lit toute l'image et on crée une matrice lui correspondant
        fread(buffer, 1, sizeof(buffer), file);
        Matrix *matrix = mat_create(rows * columns, 1);

        //On copie l'image dans la matrice 
        for (size_t j = 0; j < rows * columns; j++){
            mat_set(matrix, j, 0, buffer[j] / 255.0);
        }
        result[i] = matrix;
    }

    fclose(file);
    return result;
}

unsigned char *mnist_load_labels(char *path, size_t *count){
    //Ouverture
    FILE *file = fopen(path, "rb");
    if (!file){
        return NULL;
    }

    //On lit le header
    uint32_t magic_number = read_uint32_be(file);
    if (magic_number != 2049){
        fclose(file);
        return NULL;
    }
    uint32_t labels_count = read_uint32_be(file);

    *count = labels_count;

    //Allocation du tableau de labels
    unsigned char *result = malloc(labels_count);
    if (!result){
        fclose(file);
        return NULL;
    }

    //Lecture de tous les labels
    fread(result, 1, labels_count, file);

    fclose(file);
    return result;
}

void mnist_free_images(Matrix **images, size_t images_count){
    for (size_t i = 0; i < images_count; i++){
        mat_free(images[i]);
    }
    free(images);
}