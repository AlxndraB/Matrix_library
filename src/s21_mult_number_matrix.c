#include "s21_matrix.h"

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (s21_ptr_is_null(A) || s21_ptr_is_null(result) ||
      s21_ptr_num_is_null(&number) || A->matrix == NULL) {
    return INCORRECT;
  }

  if (isnan(number) || s21_matrix_contain_nan(A)) {
    return CALC_ERROR;
  }

  int error = OK;
  error = s21_create_matrix(A->rows, A->columns, result);

  if (!error) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
      }
    }
  }
  if (error) s21_remove_matrix(result);
  return error;
}
