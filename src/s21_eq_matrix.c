#include "s21_matrix.h"

int s21_eq_matrix(const matrix_t *A, const matrix_t *B) {
  if (s21_ptr_is_null(A) || s21_ptr_is_null(B) || A->matrix == NULL ||
      B->matrix == NULL) {
    return FAILURE;
  }

  int equal = SUCCESS;
  if (s21_is_eq_size(A, B)) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        if (fabs(A->matrix[i][j] - B->matrix[i][j]) >= 1e-6) {
          equal = FAILURE;
        }
      }
    }
  } else
    equal = FAILURE;
  return equal;
}
