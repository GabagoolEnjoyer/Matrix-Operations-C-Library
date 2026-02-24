#include "../s21_matrix.h"

int s21_determinant(matrix_t *A, double *result) {
  if (!s21_is_valid_matrix(A) || result == NULL) {
    return INCORRECT_MATRIX;
  }

  if (!s21_is_square(A)) {
    return CALCULATION_ERROR;
  }

  int n = A->rows;
  *result = 0.0;

  if (n == 1) {
    *result = A->matrix[0][0];
    return OPERATION_SUCCESS;
  }

  if (n == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
    return OPERATION_SUCCESS;
  }

  for (int j = 0; j < n; j++) {
    matrix_t minor;
    if (s21_get_minor_matrix(A, 0, j, &minor) != OPERATION_SUCCESS) {
      return CALCULATION_ERROR;
    }

    double det_minor = 0.0;
    int status = s21_determinant(&minor, &det_minor);
    s21_remove_matrix(&minor);

    if (status != OPERATION_SUCCESS) {
      return status;
    }

    *result += pow(-1, j) * A->matrix[0][j] * det_minor;
  }

  return OPERATION_SUCCESS;
}