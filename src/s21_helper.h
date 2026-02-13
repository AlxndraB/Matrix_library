#ifndef S21_HELPER_H
#define S21_HELPER_H

#include "s21_matrix.h"

int s21_ptr_is_null(const matrix_t *A);
int s21_ptr_num_is_null(const double *A);
int s21_negative_size(int rows, int columns);
int s21_matrix_contain_nan(const matrix_t *A);
int s21_is_eq_size(const matrix_t *A, const matrix_t *B);
int s21_is_square(const matrix_t *A);

#endif