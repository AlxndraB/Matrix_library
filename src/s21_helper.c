#include "s21_matrix.h"

int s21_ptr_is_null(const matrix_t *A) { return A == NULL; }

int s21_ptr_num_is_null(const double *num) { return num == NULL; }

int s21_negative_size(int rows, int columns) {
  return ((rows <= 0) || (columns <= 0));
}

int s21_matrix_contain_nan(const matrix_t *A) {
  int error = OK;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (isnan(A->matrix[i][j])) {
        error = CALC_ERROR;
      }
    }
  }
  return error;
}

int s21_is_eq_size(const matrix_t *A, const matrix_t *B) {
  return (A->rows == B->rows && A->columns == B->columns);
}

int s21_is_square(const matrix_t *A) { return (A->rows == A->columns); }