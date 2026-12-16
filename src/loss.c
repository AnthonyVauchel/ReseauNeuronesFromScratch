#include "loss.h"
#include <math.h>

double binary_cross_entropy_loss(double prediction, double expected){
    if (expected == 1){
        return -log(prediction);
    } else {
        return -log(1 - prediction);
    }
}