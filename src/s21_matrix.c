#include "s21_matrix.h"

#include <math.h>
#include <stdlib.h>

static int s21_matrix_correct(const s21_matrix *m) {
  return (m != NULL && m->matrix != NULL && m->rows > 0 && m->columns > 0);
}

int s21_create_matrix(int rows, int columns, s21_matrix *result) {
  double *area;
  int i;

  if (result == NULL || rows <= 0 || columns <= 0) {
    return (1);
  }
  result->rows = rows;
  result->columns = columns;
  result->matrix = malloc(sizeof(double *) * rows);
  if (result->matrix == NULL) {
    return (1);
  }
  area = malloc(sizeof(double) * rows * columns);
  if (area == NULL) {
    free(result->matrix);
    return (1);
  }
  for (i = 0; i < rows; i++, area += columns) {
    result->matrix[i] = area;
  }
  return (0);
}

void s21_remove_matrix(s21_matrix *m) {
  if (m == NULL) {
    return;
  }
  if (m->matrix != NULL) {
    free(m->matrix[0]);
    free(m->matrix);
  }
}

int s21_eq_matrix(s21_matrix *ma, s21_matrix *mb) {
  int i, j, rows, cols;
  if (!s21_matrix_correct(ma) || !s21_matrix_correct(mb)) {
    return (FAILURE);
  }
  rows = ma->rows;
  cols = ma->columns;
  if (mb->rows != rows || mb->columns != cols) {
    return (FAILURE);
  }
  if (ma->matrix == mb->matrix) {
    return (SUCCESS);
  }
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      if (ma->matrix[i][j] != mb->matrix[i][j] && /* for +-inf */
          fabs(ma->matrix[i][j] - mb->matrix[i][j]) >= 1e-7) {
        return (FAILURE);
      }
    }
  }
  return (SUCCESS);
}

int s21_sum_matrix(s21_matrix *ma, s21_matrix *mb, s21_matrix *mr) {
  int i, j, rows, cols;
  if (!s21_matrix_correct(ma) || !s21_matrix_correct(mb) || mr == NULL) {
    return (1);
  }
  rows = ma->rows;
  cols = ma->columns;
  if (mb->rows != rows || mb->columns != cols) {
    return (2);
  }
  if (s21_create_matrix(rows, cols, mr) != 0) {
    return (1);
  }
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      mr->matrix[i][j] = ma->matrix[i][j] + mb->matrix[i][j];
    }
  }
  return (0);
}

int s21_sub_matrix(s21_matrix *ma, s21_matrix *mb, s21_matrix *mr) {
  int i, j, rows, cols;

  if (!s21_matrix_correct(ma) || !s21_matrix_correct(mb) || mr == NULL) {
    return (1);
  }
  rows = ma->rows;
  cols = ma->columns;
  if (mb->rows != rows || mb->columns != cols) {
    return (2);
  }
  if (s21_create_matrix(rows, cols, mr) != 0) {
    return (1);
  }
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      mr->matrix[i][j] = ma->matrix[i][j] - mb->matrix[i][j];
    }
  }
  return (0);
}

int s21_mult_number(s21_matrix *ma, double num, s21_matrix *mr) {
  int i, j, rows, cols;

  if (!s21_matrix_correct(ma) || mr == NULL) {
    return (1);
  }
  rows = ma->rows;
  cols = ma->columns;
  if (s21_create_matrix(rows, cols, mr) != 0) {
    return (1);
  }
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      mr->matrix[i][j] = ma->matrix[i][j] * num;
    }
  }
  return (0);
}

int s21_mult_matrix(s21_matrix *ma, s21_matrix *mb, s21_matrix *mr) {
  int i, j, k, m, n, p;
  if (!s21_matrix_correct(ma) || !s21_matrix_correct(mb) || mr == NULL) {
    return (1);
  }
  /*
   * A*B=C
   * A is m*n
   * B is n*p
   * C is m*p
   */
  m = ma->rows;
  n = ma->columns;
  p = mb->columns;
  if (mb->rows != n) {
    return (2);
  }
  if (s21_create_matrix(m, p, mr) != 0) {
    return (1);
  }
  for (i = 0; i < m; i++) {
    for (j = 0; j < p; j++) {
      double sum = 0;
      for (k = 0; k < n; k++) {
        sum += ma->matrix[i][k] * mb->matrix[k][j];
      }
      mr->matrix[i][j] = sum;
    }
  }
  return (0);
}

int s21_transpose(s21_matrix *ma, s21_matrix *mr) {
  int i, j, rows, cols;

  if (!s21_matrix_correct(ma) || mr == NULL) {
    return (1);
  }
  rows = ma->rows;
  cols = ma->columns;
  if (s21_create_matrix(cols, rows, mr) != 0) {
    return (1);
  }
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      mr->matrix[j][i] = ma->matrix[i][j];
    }
  }
  return (0);
}

/* m is a square matrix, no checks */
/* find the determinant by the first row */
int s21_determinant_helper(const s21_matrix *m, double *res) {
  int i, j, rows;
  double sum;
  s21_matrix t;

  rows = m->rows;
  /* cols == rows since m is square */
  if (rows == 1) {
    *res = m->matrix[0][0];
    return (0);
  }
  t.matrix = malloc(sizeof(double *) * (rows - 1));
  if (t.matrix == NULL) {
    return (1);
  }
  t.rows = rows - 1;
  /* t.cols = rows - 1; */ /* useless */
  sum = 0;
  for (i = 0; i < rows; i++) {
    double det;
    /*
     * it can be optimized further, instead of updating entire t.matrix
     * it's possible to update only ~2 elements, but i'm too lazy
     */
    for (j = 0; j < i; j++) {
      t.matrix[j] = m->matrix[j] + 1;
    }
    for (j = i + 1; j < rows; j++) {
      t.matrix[j - 1] = m->matrix[j] + 1;
    }
    if (s21_determinant_helper(&t, &det) != 0) {
      free(t.matrix);
      return (1);
    }
    if (i % 2 == 0) {
      sum += det * m->matrix[i][0];
    } else {
      sum -= det * m->matrix[i][0];
    }
  }
  free(t.matrix);
  *res = sum;
  return (0);
}

int s21_determinant(s21_matrix *m, double *res) {
  if (!s21_matrix_correct(m) || res == NULL) {
    return (1);
  }
  if (m->rows != m->columns) {
    return (2);
  }
  return (s21_determinant_helper(m, res));
}
/* TODO: Implement this function */
int s21_calc_complements(s21_matrix *ma, s21_matrix *mr) {
  s21_matrix mt;
  int i, j, ii, jj, rows, cols;

  if (!s21_matrix_correct(ma) || mr == NULL) {
    return (1);
  }
  rows = ma->rows;
  cols = ma->columns;
  if (rows == 1 || cols == 1 || rows != cols) {
    return (2);
  }
  if (s21_create_matrix(rows, cols, mr) != 0) {
    return (1);
  }
  if (s21_create_matrix(rows - 1, cols - 1, &mt) != 0) {
    s21_remove_matrix(mr);
    return (1);
  }
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      double det;
      for (ii = 0; ii < i; ii++) {
        for (jj = 0; jj < j; jj++) {
          mt.matrix[ii][jj] = ma->matrix[ii][jj];
        }
        for (jj = j + 1; jj < cols; jj++) {
          mt.matrix[ii][jj - 1] = ma->matrix[ii][jj];
        }
      }
      for (ii = i + 1; ii < rows; ii++) {
        for (jj = 0; jj < j; jj++) {
          mt.matrix[ii - 1][jj] = ma->matrix[ii][jj];
        }
        for (jj = j + 1; jj < cols; jj++) {
          mt.matrix[ii - 1][jj - 1] = ma->matrix[ii][jj];
        }
      }
      if (s21_determinant(&mt, &det) != 0) {
        s21_remove_matrix(&mt);
        s21_remove_matrix(mr);
        return (1);
      }
      mr->matrix[i][j] = ((i + j) % 2 == 0 ? det : -det);
    }
  }
  s21_remove_matrix(&mt);
  return (0);
}

int s21_inverse_matrix(s21_matrix *ma, s21_matrix *mr) {
  s21_matrix mt1, mt2;
  int rows, cols;
  double det;
  if (!s21_matrix_correct(ma) || mr == NULL) {
    return (1);
  }
  rows = ma->rows;
  cols = ma->columns;
  if (rows != cols) {
    return (2);
  }
  if (s21_determinant(ma, &det) != 0) {
    return (1);
  }
  if (det == 0) {
    return (2);
  }
  if (s21_calc_complements(ma, &mt1) != 0) {
    return (1);
  }
  if (s21_transpose(&mt1, &mt2) != 0) {
    s21_remove_matrix(&mt1);
    return (1);
  }
  s21_remove_matrix(&mt1);
  if (s21_mult_number(&mt2, 1 / det, mr) != 0) {
    s21_remove_matrix(&mt2);
    return (1);
  }
  s21_remove_matrix(&mt2);
  return (0);
}
