#include <time.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tensor.h"

static bool rand_initialized = false;

static void init_tensor(tensor_t *tensor, uint8_t ndims, uint16_t *dims) {
    uint32_t vlen = 1;

    tensor->ndims = ndims;
    tensor->dims = (uint16_t *)calloc(ndims, sizeof(uint16_t));
    tensor->strides = (uint16_t *)calloc(ndims, sizeof(uint16_t));

    for(uint8_t i = ndims - 1; ; i--) {
        tensor->dims[i] = dims[i];
        tensor->strides[i] = vlen;
        vlen = vlen * dims[i];
        assert(vlen <= UINT16_MAX);

        if (i == 0) break;
    }

    tensor->vlen = vlen;
    tensor->vector = (double *)calloc(vlen, sizeof(double));
}

static void print(double *base, uint8_t ndims, uint16_t *dims, uint16_t *strides) {
    double *ptr = base;

    if (ndims == 1) {
        for(uint8_t i = 0; i < dims[0]; i++) {
            printf("%f\t", *ptr);
            ptr = ptr + strides[0];
        }

        printf("\n");
        return;
    }

    for(uint8_t i = 0; i < dims[0]; i++) {
        print(ptr, ndims - 1, dims + 1, strides + 1);
        ptr = ptr + strides[0];
    }
}

tensor_t *tensor_zero(uint8_t ndims, uint16_t *dims) {
    tensor_t *tensor = (tensor_t *)malloc(sizeof(tensor_t));

    init_tensor(tensor, ndims, dims);
    memset((void *)tensor->vector, 0, sizeof(double) * tensor->vlen);

    return tensor;
}

tensor_t *tensor_init_rand(uint8_t ndims, uint16_t *dims) {
    if (!rand_initialized) {
        rand_initialized = true;
        srandom(time(NULL));
    }

    tensor_t *tensor = (tensor_t *)malloc(sizeof(tensor_t));

    init_tensor(tensor, ndims, dims);
    for(uint16_t i = 0; i < tensor->vlen; i++)
        tensor->vector[i] = random() % 5;

    return tensor;
}

tensor_t *tensor_add(tensor_t *mat_a, tensor_t *mat_b) {
    tensor_t *result;
    uint16_t vlen_a = mat_a->vlen;
    uint16_t vlen_b = mat_b->vlen;

    assert(vlen_a == vlen_b);

    for(uint16_t i = 0; i < mat_a->ndims; i++)
        assert(mat_a->dims[i] == mat_b->dims[i]);

    result = tensor_zero(mat_a->ndims, mat_a->dims);

    for(uint16_t i = 0; i < vlen_a; i++)
        result->vector[i] = mat_a->vector[i] + mat_b->vector[i];

    return result;
}

tensor_t *tensor_mul(tensor_t *mat_a, tensor_t *mat_b) {
    tensor_t *result;
    uint16_t vlen_a = mat_a->vlen;
    uint16_t vlen_b = mat_b->vlen;

    assert(vlen_a == vlen_b);

    for(uint16_t i = 0; i < mat_a->ndims; i++)
        assert(mat_a->dims[i] == mat_b->dims[i]);

    result = tensor_zero(mat_a->ndims, mat_a->dims);

    for(uint16_t i = 0; i < vlen_a; i++)
        result->vector[i] = mat_a->vector[i] * mat_b->vector[i];

    return result;
}

tensor_t *tensor_relu(tensor_t *tensor) {
    uint16_t vlen = tensor->vlen;
    tensor_t *result = tensor_zero(tensor->ndims, tensor->dims);

    for(uint16_t i = 0; i < vlen; i++) {
        result->vector[i] = tensor->vector[i] < 0.0 ? 0.0 : tensor->vector[i];
    }

    return result;
}

tensor_t *tensor_convolve(tensor_t *tensor_a, tensor_t *tensor_b) {
    assert(tensor_a->ndims == 1);
    assert(tensor_b->ndims == 1);

    double sum = 0.0;
    uint16_t vlen_a = tensor_a->vlen;
    uint16_t vlen_b = tensor_b->vlen;
    uint16_t start_a, start_b, end;
    uint16_t dims[] = {vlen_a + vlen_b - 1};
    tensor_t *result = tensor_zero(1, dims);

    for(uint16_t i = 0; i < dims[0]; i++) {
        sum = 0.0;
        start_a = i < vlen_a ? i : vlen_a - 1;
        start_b = i < vlen_a ? 0 : i - vlen_a + 1;
        end = i >= vlen_b ? i - vlen_b + 1 : 0;

        for(uint16_t j = start_a, k = start_b; ;) {
            sum += tensor_a->vector[j] * tensor_b->vector[k];
            if (j == end)
                break;
            j--;
            k++;
        }

        result->vector[i] = sum;
    }

    return result;
}

void tensor_print(tensor_t *tensor) {
    print(tensor->vector, tensor->ndims, tensor->dims, tensor->strides);
}

tensor_t *tensor_set_from_vector(uint8_t ndims, uint16_t *dims, double *vec, uint32_t vlen) {
    tensor_t *tensor = tensor_zero(ndims, dims);
    assert(vlen == tensor->vlen);

    for (uint32_t i = 0; i < vlen; i++) {
        tensor->vector[i] = vec[i];
    }

    return tensor;
}
