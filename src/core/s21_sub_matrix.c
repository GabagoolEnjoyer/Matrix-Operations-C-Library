#include "../s21_matrix.h"

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!(s21_is_valid_matrix(A) && s21_is_valid_matrix(B))) {
    return INCORRECT_MATRIX;
  }

  if ((!s21_is_compatible(A, B)) || (result == NULL)) {
    return CALCULATION_ERROR;
  }

  int flag = OPERATION_SUCCESS;
  if (s21_create_matrix(A->rows, A->columns, result) != 0) {
    flag = CALCULATION_ERROR;
  }

  if (flag == OPERATION_SUCCESS) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
      }
    }
  }

  return flag;
}