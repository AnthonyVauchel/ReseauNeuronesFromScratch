#ifndef MNIST_H
#define MNIST_H

#include <stdint.h>
#include <stdio.h>
#include "matrix.h"

uint32_t read_uint32_be(FILE *file);
Matrix **mnist_load_images(char *path, size_t *count);
unsigned char *mnist_load_labels(char *path, size_t *count);
void mnist_free_images(Matrix **images, size_t images_count);

#endif