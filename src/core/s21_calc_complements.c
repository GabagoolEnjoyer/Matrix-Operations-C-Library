#include "../s21_matrix.h"

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (!s21_is_valid_matrix(A)) {
    return INCORRECT_MATRIX;
  }

  if (!s21_is_square(A)) {
    return CALCULATION_ERROR;
  }

  if (result == NULL) {
    return CALCULATION_ERROR;
  }

  int flag = s21_create_matrix(A->rows, A->columns, result);
  if (flag != OPERATION_SUCCESS) {
    return flag;
  }

  if (A->rows == 1) {
    result->matrix[0][0] = 1;
    return OPERATION_SUCCESS;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      matrix_t minor;
      double minor_det = 0.0;

      flag = s21_get_minor_matrix(A, i, j, &minor);
      if (flag != OPERATION_SUCCESS) {
        s21_remove_matrix(result);
        return flag;
      }

      flag = s21_determinant(&minor, &minor_det);
      s21_remove_matrix(&minor);
      if (flag != OPERATION_SUCCESS) {
        s21_remove_matrix(result);
        return flag;
      }

      result->matrix[i][j] = minor_det * pow(-1, i + j);
    }
  }

  return OPERATION_SUCCESS;
}