#ifndef TENSOR_H
#define TENSOR_H

#include <stdint.h>

typedef struct {
    uint8_t ndims;
    uint32_t vlen;
    uint16_t *dims;
    uint16_t *strides;
    double *vector;
} tensor_t;

tensor_t *tensor_zero(uint8_t ndims, uint16_t *dims);
tensor_t *tensor_init_rand(uint8_t ndims, uint16_t *dims);
tensor_t *tensor_add(tensor_t *, tensor_t *);
tensor_t *tensor_mul(tensor_t *, tensor_t *);
tensor_t *tensor_relu(tensor_t *);
tensor_t *tensor_convolve(tensor_t *, tensor_t *);

void tensor_print(tensor_t *);
tensor_t *tensor_set_from_vector(uint8_t, uint16_t *, double *, uint32_t);

#endif
