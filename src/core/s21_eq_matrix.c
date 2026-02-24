#include "../s21_matrix.h"

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  if (!(s21_is_valid_matrix(A) && s21_is_valid_matrix(B))) {
    return FAILURE;
  }

  if (!s21_is_compatible(A, B)) {
    return FAILURE;
  }

  int flag = SUCCESS;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPSILON) {
        flag = FAILURE;
      }
    }
  }

  return flag;
}