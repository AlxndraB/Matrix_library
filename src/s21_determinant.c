#include "s21_matrix.h"

void s21_copy_matrix(matrix_t *A, matrix_t *copy);
bool s21_zero_row_or_column(const matrix_t *A);

int s21_determinant(matrix_t *A, double *result) {
  if (s21_ptr_is_null(A) || s21_ptr_num_is_null(result) || A->matrix == NULL) {
    return INCORRECT;
  }

  if (s21_matrix_contain_nan(A) || !s21_is_square(A)) {
    return CALC_ERROR;
  }

  if (s21_zero_row_or_column(A) || A->rows == 1) {
    if (s21_zero_row_or_column(A))
      *result = 0.0;
    else if (A->rows == 1)
      *result = A->matrix[0][0];
    return OK;
  }

  matrix_t copy;
  int error = s21_create_matrix(A->rows, A->columns, &copy);
  if (!error) {
    s21_copy_matrix(A, &copy);
    int m_size = A->rows;
    *result = 1.0;

    for (int i = 0; i < m_size; i++) {
      int lead_row = i;
      for (int j = i + 1; j < m_size; j++) {
        if (fabs(copy.matrix[j][i]) > fabs(copy.matrix[lead_row][i])) {
          lead_row = j;
        }
      }

      if (lead_row != i) {
        for (int j = 0; j < m_size; j++) {
          double a = copy.matrix[i][j];
          copy.matrix[i][j] = copy.matrix[lead_row][j];
          copy.matrix[lead_row][j] = a;
        }
        *result *= -1;
      }

      for (int j = i + 1; j < m_size; j++) {
        double factor = copy.matrix[j][i] / copy.matrix[i][i];
        for (int k = i; k < m_size; k++) {
          copy.matrix[j][k] = copy.matrix[j][k] - factor * copy.matrix[i][k];
        }
      }
      *result *= copy.matrix[i][i];
    }
  }
  s21_remove_matrix(&copy);
  return error;
}

void s21_copy_matrix(matrix_t *A, matrix_t *copy) {
  for (int i = 0; i < copy->rows; i++) {
    for (int j = 0; j < copy->columns; j++) {
      copy->matrix[i][j] = A->matrix[i][j];
    }
  }
}

bool s21_zero_row_or_column(const matrix_t *A) {
  bool zero_row = false;
  bool zero_column = false;
  int zero_el = 0;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j]) < 1e-6) zero_el++;
    }
    if (zero_el == A->columns) zero_row = true;
    zero_el = 0;
  }

  for (int j = 0; j < A->columns; j++) {
    for (int i = 0; i < A->rows; i++) {
      if (fabs(A->matrix[i][j]) < 1e-6) zero_el++;
    }
    if (zero_el == A->rows) zero_column = true;
    zero_el = 0;
  }
  return (zero_row || zero_column);
}