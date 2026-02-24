#define SUCCESS 1
#define FAILURE 0
#define OPERATION_SUCCESS 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2
// for comparison
#define EPSILON 1e-06

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} matrix_t;

/*Creating matrices*/
int s21_create_matrix(int rows, int columns, matrix_t *result);
/*Cleaning of matrices */
void s21_remove_matrix(matrix_t *A);
/*Matrix comparison (eq_matrix)*/
int s21_eq_matrix(matrix_t *A, matrix_t *B);
/*Adding matrices*/
int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
/*Subtracting matrices*/
int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
/*Matrix multiplication by scalar*/
int s21_mult_number(matrix_t *A, double number, matrix_t *result);
/*Multiplication of two matrices*/
int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
/*Matrix transpose*/
int s21_transpose(matrix_t *A, matrix_t *result);
/*Minor of matrix and matrix of algebraic complements */
int s21_calc_complements(matrix_t *A, matrix_t *result);
/*Matrix determinant*/
int s21_determinant(matrix_t *A, double *result);
/*Inverse of the matrix*/
int s21_inverse_matrix(matrix_t *A, matrix_t *result);

// helpers
void free_new_matrix(double **new_matrix, int i);
int s21_is_valid_matrix(const matrix_t *A);
int s21_is_compatible(const matrix_t *A, const matrix_t *B);
int s21_is_square(const matrix_t *A);
int s21_get_minor_matrix(const matrix_t *A, int row, int column,
                         matrix_t *minor_matrix);
int s21_get_minor_determinant(const matrix_t *A, int row, int column,
                              matrix_t *minor_matrix, double *result);
int s21_calc_complements_helper(const matrix_t *A, int i, int j,
                                matrix_t *result);