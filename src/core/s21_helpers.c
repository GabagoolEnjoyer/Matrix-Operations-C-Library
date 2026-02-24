#include "../s21_matrix.h"

void free_new_matrix(double **new_matrix, int i) {
  if (new_matrix) {
    for (int j = 0; j < i; j++) {
      if (new_matrix[j]) {
        free(new_matrix[j]);
      }
    }
    free(new_matrix);
  }
}

int s21_is_valid_matrix(const matrix_t *A) {
  return (A != NULL && A->matrix != NULL && A->rows > 0 && A->columns > 0);
}

int s21_is_compatible(const matrix_t *A, const matrix_t *B) {
  return ((A->rows == B->rows) && (A->columns == B->columns));
}

int s21_is_square(const matrix_t *A) {
  return (s21_is_valid_matrix(A) && (A->rows == A->columns));
}

int s21_get_minor_matrix(const matrix_t *A, int row, int column,
                         matrix_t *minor_matrix) {
  if (!s21_is_valid_matrix(A) || row >= A->rows || column >= A->columns)
    return INCORRECT_MATRIX;

  int status = s21_create_matrix(A->rows - 1, A->columns - 1, minor_matrix);
  if (status != OPERATION_SUCCESS) return status;

  for (int i = 0, m_i = 0; i < A->rows; i++) {
    if (i == row) continue;
    for (int j = 0, m_j = 0; j < A->columns; j++) {
      if (j == column) continue;
      minor_matrix->matrix[m_i][m_j++] = A->matrix[i][j];
    }
    m_i++;
  }

  return OPERATION_SUCCESS;
}