#include "../s21_matrix.h"

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (!s21_is_valid_matrix(A)) {
    return INCORRECT_MATRIX;
  }

  if (result == NULL) {
    return CALCULATION_ERROR;
  }

  int flag = OPERATION_SUCCESS;
  if (s21_create_matrix(A->rows, A->columns, result) != 0) {
    flag = CALCULATION_ERROR;
  }

  if (flag == OPERATION_SUCCESS) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
      }
    }
  }

  return flag;
}