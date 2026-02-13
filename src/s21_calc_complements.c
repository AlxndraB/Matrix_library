#include "s21_matrix.h"

void s21_minor_matrix_fill(matrix_t *minor_matrix, matrix_t *A, int x, int y);

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (s21_ptr_is_null(A) || s21_ptr_is_null(result) || A->matrix == NULL) {
    return INCORRECT;
  }

  if (s21_matrix_contain_nan(A) || !s21_is_square(A)) {
    return CALC_ERROR;
  }

  int error = OK;
  error = s21_create_matrix(A->rows, A->columns, result);
  double determinant = 0.0;

  if (A->rows == 1) {
    error = s21_determinant(A, &determinant);
    if (!error) result->matrix[0][0] = determinant;
  } else {
    for (int i = 0; i < A->rows; i++) {
      int sign = 1;
      if (i % 2 == 0 || i == 0)
        sign = 1;
      else
        sign = -1;
      for (int j = 0; j < A->columns; j++) {
        matrix_t minor_matrix;

        error = s21_create_matrix(A->rows - 1, A->columns - 1, &minor_matrix);
        if (!error) {
          s21_minor_matrix_fill(&minor_matrix, A, i, j);
          error = s21_determinant(&minor_matrix, &determinant);
          s21_remove_matrix(&minor_matrix);
        }

        if (!error) result->matrix[i][j] = sign * determinant;
        sign *= -1;
      }
    }
  }
  if (error) s21_remove_matrix(result);
  return error;
}

void s21_minor_matrix_fill(matrix_t *minor_matrix, matrix_t *A, int x, int y) {
  int k = 0;
  int l = 0;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (i != x && j != y) {
        minor_matrix->matrix[k][l] = A->matrix[i][j];
        l++;
        if (l == minor_matrix->columns) k++;
      }
    }
    l = 0;
  }
}