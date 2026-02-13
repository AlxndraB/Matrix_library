#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (s21_ptr_is_null(result) || s21_negative_size(rows, columns)) {
    return INCORRECT;
  }

  int error = OK;
  result->matrix = (double **)calloc(rows, sizeof(double *));

  if (result->matrix == NULL) {
    error = INCORRECT;
  }

  if (!error) {
    for (int i = 0; i < rows; i++) {
      result->matrix[i] = (double *)calloc(columns, sizeof(double));
      if (result->matrix[i] == NULL) {
        error = INCORRECT;
      }
    }
  }

  if (!error) {
    result->rows = rows;
    result->columns = columns;
  } else {
    free(result->matrix);
  }

  return error;
}
