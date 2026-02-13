#include "s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_ptr_is_null(A) || s21_ptr_is_null(B) || s21_ptr_is_null(result) ||
      A->matrix == NULL || B->matrix == NULL) {
    return INCORRECT;
  }

  if (s21_matrix_contain_nan(B) || s21_matrix_contain_nan(A) ||
      A->columns != B->rows) {
    return CALC_ERROR;
  }

  int error = OK;
  error = s21_create_matrix(A->rows, B->columns, result);

  if (!error) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < B->columns; j++) {
        for (int k = 0; k < A->columns; k++) {
          result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
        }
      }
    }
  }
  if (error) s21_remove_matrix(result);
  return error;
}