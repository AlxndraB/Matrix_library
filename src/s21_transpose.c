#include "s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
  if (s21_ptr_is_null(A) || s21_ptr_is_null(result) || A->matrix == NULL) {
    return INCORRECT;
  }

  if (s21_matrix_contain_nan(A)) {
    return CALC_ERROR;
  }

  int error = OK;
  error = s21_create_matrix(A->columns, A->rows, result);

  if (!error) {
    for (int i = 0; i < A->columns; i++) {
      for (int j = 0; j < A->rows; j++) {
        result->matrix[i][j] = A->matrix[j][i];
      }
    }
  }
  if (error) s21_remove_matrix(result);
  return error;
}