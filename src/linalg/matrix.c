#include <assert.h>
#include <stdint.h>

#include "tensor.h"

tensor_t *matrix_mul_scalar(tensor_t *mat, double multiplier) {
    tensor_t *result = tensor_zero(mat->ndims, mat->dims);
    uint16_t vlen = mat->vlen;

    for(uint16_t i = 0; i < vlen; i++) {
        mat->vector[i] *= multiplier;
    }

    return result;
}

tensor_t *matrix_mul_vector(tensor_t *mat, tensor_t *vec) {
    assert(mat->ndims == 2);
    assert(vec->ndims == 1);
    assert(mat->dims[1] == vec->dims[0]);

    tensor_t *result;
    uint16_t dims[1] = {mat->dims[0]};
    uint8_t rows = mat->dims[0], cols = mat->dims[1];
    int idx = 0;

    result = tensor_zero(1, dims);

#if 0
    double *base_b = vec->vector;
    double *ptr_a = mat->vector, *ptr_b = vec->vector, *ptr_c;

    ptr_c = result->vector;

    for(int r = 0; r < rows; r++) {
        double val = 0;
        double *temp_a = ptr_a;

        for(int c = 0; c < cols; c++) {
            val += *temp_a * *ptr_b;
            temp_a += mat->strides[1];
            ptr_b += vec->strides[0];
        }
        *ptr_c = val;
        ptr_a += mat->strides[0];
        ptr_b = base_b;
        ptr_c += result->strides[0];
    }
#endif

    for(int r = 0; r < rows; r++) {
        double val = 0;

        for(int c = 0; c < cols; c++)
            val += mat->vector[idx++] * vec->vector[c];

        result->vector[r] = val;
    }

    return result;
}

tensor_t *matrix_mul_matrix(tensor_t *mat_a, tensor_t *mat_b) {
    assert(mat_a->ndims == 2);
    assert(mat_b->ndims == 2);
    assert(mat_b->dims[0] == mat_a->dims[1]);

    uint16_t dims[2] = {mat_a->dims[0], mat_b->dims[1]};
    uint8_t rows = mat_a->dims[0], mid = mat_a->dims[1], cols = mat_b->dims[1];
    tensor_t *result = tensor_zero(2, dims);
    int idx = 0, idx_a = 0, idx_b = 0;

#if 0
    double *base_a = mat_a->vector, *base_b = mat_b->vector, *base_c;
    double *ptr_a = base_a, *ptr_b = base_b, *ptr_c;

    base_c = result->vector;
    ptr_c = base_c;

    for(int r = 0; r < rows; r++) {
        for(int c = 0; c < cols; c++) {
            double val = 0;
            double *temp_a = ptr_a, *temp_b = ptr_b;

            for(int k = 0; k < mid; k++) {
                val += *temp_a * *temp_b;
                temp_a += mat_a->strides[1];
                temp_b += mat_b->strides[0];
            }

            *ptr_c = val;
            ptr_b += mat_b->strides[1];
            ptr_c += result->strides[1];
        }
        ptr_a += mat_a->strides[0];
        ptr_b = base_b;
    }
#endif

    for(int r = 0; r < rows; r++) {
        for(int c = 0; c < cols; c++) {
            double val = 0;

            for(int k = 0; k < mid; k++) {
                val += mat_a->vector[idx_a] * mat_b->vector[idx_b];
                idx_a += mat_a->strides[1];
                idx_b += mat_b->strides[0];
            }

            result->vector[idx++] = val;
            idx_a -= mat_a->strides[0];
            idx_b = (c + 1) * mat_b->strides[1];
        }

        idx_a += mat_a->strides[0];
        idx_b = 0;
    }

    return result;
}

tensor_t *matrix_add_vector(tensor_t *mat, tensor_t *vec) {
    // TODO: Handle different axes and broadcasting?
    // Assumption, len(vec) matches number of columns of matrix
    uint16_t vec_len = vec->vlen;
    assert(mat->dims[1] == vec_len);

    tensor_t *result = tensor_zero(mat->ndims, mat->dims);
    uint16_t rows = mat->dims[0];
    int idx = 0;

    for(uint8_t i = 0; i < rows; i++) {
        for(uint8_t j = 0; j < vec_len; j++) {
            result->vector[idx] = mat->vector[idx] + vec->vector[j];
            idx++;
        }
    }

    return result;
}

tensor_t *matrix_add_matrix(tensor_t *mat_a, tensor_t *mat_b) {
    assert(mat_a->dims[0] == mat_b->dims[0]);
    assert(mat_a->dims[1] == mat_b->dims[1]);

    tensor_t *result = tensor_zero(mat_a->ndims, mat_a->dims);
    uint16_t vlen = mat_a->vlen;

    for(uint16_t i = 0; i < vlen; i++) {
        result->vector[i] = mat_a->vector[i] + mat_b->vector[i];
    }

    return result;
}

void matrix_transpose(tensor_t *mat) {
    uint8_t temp = mat->dims[0];
    mat->dims[0] =  mat->dims[1];
    mat->dims[1] = temp;

    temp = mat->strides[0];
    mat->strides[0] = mat->strides[1];
    mat->strides[1] = temp;
}

