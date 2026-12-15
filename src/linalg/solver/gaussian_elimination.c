#include <assert.h>
#include <stdint.h>
#include <stdint.h>

#include "linalg/core/tensor.h"

static void swap_rows(uint16_t r1, uint16_t r2, uint16_t cols, double *vector) {
    double temp;
    r1 *= cols, r2 *= cols;

    for(uint16_t i = 0; i < cols; i++) {
        temp = vector[r1 + i];
        vector[r1 + i] = vector[r2 + i];
        vector[r2 + i] = temp;
    }
}

/*
 * Gaussian elimination with partial pivoting. According to "numerical recipes" [1],
 * partial pivoting nearly as good as full pivoting. Partial pivoting refers to
 * interchanging rows so that a suitable element is on the diagonal. Full pivoting
 * is when columns are also interchanged with rows. The point of pivoting is to ensure
 * there is not 0 on the diagonal (because that would result in a divide-by-0), but
 * also to ensure numerical stability.
 */
tensor_t *gaussian_elimination(tensor_t *mat) {
    assert(mat->ndims == 2);
    assert(mat->dims[0] == mat->dims[1]); // mat is a square matrix

    uint16_t rows = mat->dims[0], cols = mat->dims[1];
    uint16_t pivot_col = 0, pivot_row = 0, init_row = 0;
    double element = 0.0, factor = 1, *vector = mat->vector;

    for(uint16_t pivot_col = 0; pivot_col < cols - 1; pivot_col++) {
        element = 0.0;
        for(uint16_t j = init_row; j < rows; j++) {
            double temp = vector[j * cols + pivot_col];
            if (temp < 0) temp = -temp;

            if (temp > element) {
                element = temp;
                pivot_row = j;
            }
        }

        if (element == 0) {
            continue;
        }

        swap_rows(init_row, pivot_row, cols, vector);

        for(uint16_t j = init_row + 1; j < rows; j++) {
            factor = vector[j * cols + pivot_col] / vector[init_row * cols + pivot_col];
            vector[j * cols + pivot_col] = 0;
            for(uint16_t k = pivot_col + 1; k < cols; k++) {
                vector[j * cols + k] -= vector[init_row * cols + k] * factor;
            }
        }

        init_row++;
    }
}
