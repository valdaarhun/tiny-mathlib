#include <stdio.h>
#include <stdint.h>

#include "linalg/core/matrix.h"
#include "linalg/core/tensor.h"

int main() {
    double input[] = {0, 0, 0, 1, 1, 0, 1, 1};
    uint16_t dims[] = {4, 2};
    tensor_t *input_tensor = tensor_set_from_vector(2, dims, input, sizeof(input) / sizeof(double));
    printf("X\n");
    tensor_print(input_tensor);

    double weights[] = {1, 1, 1, 1};
    dims[0] = 2, dims[1] = 2;
    tensor_t *weights_tensor = tensor_set_from_vector(2, dims, weights, sizeof(weights) / sizeof(double));
    printf("\nW\n");
    tensor_print(weights_tensor);

    double bias[] = {0, -1};
    dims[0] = 2;
    tensor_t *bias_tensor = tensor_set_from_vector(1, dims, bias, sizeof(bias) / sizeof(double));
    printf("\nb\n");
    tensor_print(bias_tensor);

    printf("\nXW + b\n");
    tensor_t *first_layer_pre_activation = matrix_add_vector(matrix_mul_matrix(input_tensor, weights_tensor), bias_tensor);
    tensor_print(first_layer_pre_activation);

    tensor_t *first_layer = tensor_relu(first_layer_pre_activation);
    printf("\nY1\n");
    tensor_print(first_layer);

    double weights2[] = {1, -2};
    dims[0] = 2;
    tensor_t *weights2_tensor = tensor_set_from_vector(1, dims, weights2, sizeof(weights2) / sizeof(double));
    printf("\nW2\n");
    tensor_print(weights2_tensor);

    tensor_t *second_layer = matrix_mul_vector(first_layer, weights2_tensor);

    printf("\nY2\n");
    tensor_print(second_layer);
}
