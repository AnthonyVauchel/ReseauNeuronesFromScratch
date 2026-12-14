#include "activation.h"

double sigmoid(double value){
    return 1 / (1 + exp(-value));
}

double sigmoid_prime(double value){
    double s = sigmoid(value);
    return s * (1 - s);
}

double relu(double value){
    //value si value > 0 sinon 0
    return value > 0 ? value : 0;
}

double relu_prime(double value){
    //1 si value > 0 sinon 0
    return value > 0 ? 1 : 0;
}