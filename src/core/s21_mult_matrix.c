#include "../s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int flag = OPERATION_SUCCESS;

  if (!s21_is_valid_matrix(A) || !s21_is_valid_matrix(B)) {
    flag = INCORRECT_MATRIX;
  }

  if (flag == OPERATION_SUCCESS && A->columns != B->rows) {
    flag = CALCULATION_ERROR;
  }

  if (flag == OPERATION_SUCCESS) {
    flag = s21_create_matrix(A->rows, B->columns, result);
  }

  if (flag == OPERATION_SUCCESS) {
    for (int i = 0; i < result->rows; i++) {
      for (int j = 0; j < result->columns; j++) {
        result->matrix[i][j] = 0;
      }
    }

    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < B->columns; j++) {
        for (int k = 0; k < A->columns; k++) {
          result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
        }
      }
    }
  }

  return flag;
}