#include "../s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
  if (!s21_is_valid_matrix(A)) {
    return INCORRECT_MATRIX;
  }

  if (result == NULL) {
    return CALCULATION_ERROR;
  }

  int flag = -1;
  flag = s21_create_matrix(A->columns, A->rows, result);

  if (flag == OPERATION_SUCCESS) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[j][i] = A->matrix[i][j];
      }
    }
  }

  return flag;
}