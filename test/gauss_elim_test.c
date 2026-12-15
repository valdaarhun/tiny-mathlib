#include <assert.h>
#include <stdio.h>
#include <stdint.h>

#include "linalg/core/tensor.h"
#include "linalg/solver/gaussian_elimination.h"

static void test_1() {
    uint16_t dims[] = {3, 3};
    double vector[] = {
        3.000000, 1.000000, 4.000000,
        4.000000, 2.000000, 2.000000,
        1.000000, 1.000000, 2.000000
    };
    tensor_t *mat = tensor_set_from_vector(2, dims, vector, 9);
    gaussian_elimination(mat);

    double row_reduced_vector[] = {
        4, 2, 2,
        0, -0.5, 2.5,
        0, 0, 4
    };

    for(uint16_t i = 0; i < 9; i++) {
        assert(mat->vector[i] == row_reduced_vector[i]);
    }
}

static void test_2() {
    uint16_t dims[] = {4, 4};
    double vector[] = {
        4, 4, 1, 3,
        0, 2, 2, 2,
        4, 0, 2, 3,
        1, 1, 1, 1
    };

    tensor_t *mat = tensor_set_from_vector(2, dims, vector, 16);
    gaussian_elimination(mat);

    double row_reduced_vector[] = {
        4, 4, 1, 3,
        0, -4, 1, 0,
        0, 0, 2.5, 2,
        0, 0, 0, -0.35
    };

    for(uint16_t i = 0; i < 16; i++) {
        assert(mat->vector[i] == row_reduced_vector[i]);
    }
}

int main() {
    test_1();
    test_2();

    return 0;
}
