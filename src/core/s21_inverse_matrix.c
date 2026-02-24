#include "../s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (!s21_is_valid_matrix(A)) return INCORRECT_MATRIX;
  if (s21_is_square(A) != 1) return CALCULATION_ERROR;
  if (result == NULL) return CALCULATION_ERROR;

  double determinant = 0.0;
  int flag = OPERATION_SUCCESS;

  flag = s21_determinant(A, &determinant);
  if (flag == OPERATION_SUCCESS)
    flag = determinant != 0 ? OPERATION_SUCCESS : CALCULATION_ERROR;
  if (flag == OPERATION_SUCCESS && fabs(determinant) < EPSILON)
    flag = CALCULATION_ERROR;

  matrix_t complement_matrix = {0}, transposed_complement_matrix = {0};
  if (flag == OPERATION_SUCCESS)
    flag = s21_calc_complements(A, &complement_matrix);
  if (flag == OPERATION_SUCCESS)
    flag = s21_transpose(&complement_matrix, &transposed_complement_matrix);
  if (flag == OPERATION_SUCCESS)
    flag = s21_mult_number(&transposed_complement_matrix, 1.0 / determinant,
                           result);

  s21_remove_matrix(&complement_matrix);
  s21_remove_matrix(&transposed_complement_matrix);

  return flag;
}