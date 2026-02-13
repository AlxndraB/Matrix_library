#include "s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (s21_ptr_is_null(A) || s21_ptr_is_null(result) || A->matrix == NULL) {
    return INCORRECT;
  }

  if (s21_matrix_contain_nan(A) || !s21_is_square(A)) {
    return CALC_ERROR;
  }

  int error = OK;
  double determinant;
  error = s21_determinant(A, &determinant);

  if (!error && fabs(determinant) >= 1e-6) {
    if (A->columns == 1) {
      error = s21_create_matrix(A->rows, A->columns, result);
      if (fabs(A->matrix[0][0]) >= 1e-6 && !error)
        result->matrix[0][0] = 1.0 / A->matrix[0][0];
      else
        error = CALC_ERROR;
    } else {
      matrix_t add_alg;
      matrix_t trans;

      error = s21_calc_complements(A, &add_alg);
      if (!error) error = s21_transpose(&add_alg, &trans);
      if (!error) error = s21_mult_number(&trans, 1.0 / determinant, result);

      s21_remove_matrix(&add_alg);
      s21_remove_matrix(&trans);
    }
  } else
    error = CALC_ERROR;
  return error;
}