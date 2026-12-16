#ifndef ACTIVATION_H
#define ACTIVATION_H

#include <math.h>
#include <stdio.h>

double sigmoid(double value);
double sigmoid_prime(double value);
double relu(double value);
double relu_prime(double value);

#endif