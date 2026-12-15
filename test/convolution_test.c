#include <assert.h>
#include <stdio.h>
#include <stdint.h>

#include "linalg/core/tensor.h"

int main() {
    double vec_a[] = {3, 1, 4};
    double vec_b[] = {2, 1, 4, 3};
    uint16_t dims_a[] = {3};
    uint16_t dims_b[] = {4};
    tensor_t *tensor_a = tensor_set_from_vector(1, dims_a, vec_a, 3);
    tensor_t *tensor_b = tensor_set_from_vector(1, dims_b, vec_b, 4);
    tensor_t *tensor_c = tensor_convolve(tensor_a, tensor_b);

    assert(tensor_c->dims[0] == 6);
    assert(tensor_c->vector[0] == 6);
    assert(tensor_c->vector[1] == 5);
    assert(tensor_c->vector[2] == 21);
    assert(tensor_c->vector[3] == 17);
    assert(tensor_c->vector[4] == 19);
    assert(tensor_c->vector[5] == 12);

    return 0;
}
