#ifndef MATRIX_H
#define MATRIX_H

#include "tensor.h"

tensor_t *matrix_mul_scalar(tensor_t *, double);
tensor_t *matrix_mul_vector(tensor_t *, tensor_t *);
tensor_t *matrix_mul_matrix(tensor_t *, tensor_t *);
tensor_t *matrix_add_vector(tensor_t *, tensor_t *);
tensor_t *matrix_add_matrix(tensor_t *, tensor_t *);
void matrix_transpose(tensor_t *);

#endif
