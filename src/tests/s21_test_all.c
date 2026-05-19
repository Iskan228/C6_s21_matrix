#include <check.h>
#include <stdlib.h>
#include <time.h>

#include "s21_matrix.h"

#define MTX_INIT \
  { NULL, 3, 3 }

void s21_make_I_matrix(s21_matrix* m) {
  int i, j;
  for (i = 0; i < m->rows; i++) {
    for (j = 0; j < m->columns; j++) {
      m->matrix[i][j] = i == j;
    }
  }
}

START_TEST(test_s21_create_matrix) {
  s21_matrix m = MTX_INIT, mb = MTX_INIT;
  int i;

  /* test incorrect inputs */
#define T(a, b, c) ck_assert(s21_create_matrix((a), (b), (c)) == 1)
  T(12, 12, NULL);
  T(0, 0, &m);
  T(-1, 13, &m);
  T(13, -1, &m);
#undef T
  srand(time(NULL));
  for (i = 0; i < 10; i++) {
    int r, c;

    m.rows = m.columns = -1;
    m.matrix = NULL;
    r = rand() % 100 + 5;
    c = rand() % 100 + 5;
    ck_assert(s21_create_matrix(r, c, &m) == 0 && m.matrix != NULL &&
              m.rows == r && m.columns == c);
    s21_remove_matrix(&m);
  }
  ck_assert(s21_create_matrix(10, 10, &m) == 0);
  ck_assert(s21_create_matrix(10, 10, &mb) == 0);
  ck_assert(m.matrix != mb.matrix);
  s21_remove_matrix(&m);
  s21_remove_matrix(&mb);
  s21_remove_matrix(NULL);
}
END_TEST

START_TEST(test_s21_eq_matrix) {
  s21_matrix ma = MTX_INIT, mb = MTX_INIT;
  int t;
  double* tmp; /* just a placeholder */

  ck_assert(SUCCESS == 1);
  ck_assert(FAILURE == 0);
  /* check correctness for two equal matrices */
  srand(time(NULL));
  for (t = 0; t < 3; t++) {
    int r, c, i, j;

    r = rand() % 100 + 5;
    c = rand() % 100 + 5;
    ck_assert(s21_create_matrix(r, c, &ma) == 0);
    ck_assert(s21_create_matrix(r, c, &mb) == 0);
    for (i = 0; i < r; i++) {
      for (j = 0; j < c; j++) {
        ma.matrix[i][j] = mb.matrix[i][j] = rand() % 1000;
      }
    }
    ck_assert(s21_eq_matrix(&ma, &mb) == SUCCESS);
    ck_assert(s21_eq_matrix(&ma, &ma) == SUCCESS);
    s21_remove_matrix(&ma);
    s21_remove_matrix(&mb);
  }
  /* check correctness for two inequal matrices of different sizes */
  for (t = 0; t < 3; t++) {
    int r1, c1, r2, c2, i, j;

    r1 = rand() % 100 + 5;
    c1 = rand() % 100 + 5;
    do {
      r2 = rand() % 100 + 5;
    } while (r1 == r2);
    do {
      c2 = rand() % 100 + 5;
    } while (c1 == c2);
    ck_assert(s21_create_matrix(r1, c1, &ma) == 0);
    ck_assert(s21_create_matrix(r2, c2, &mb) == 0);
    for (i = 0; i < r1; i++) {
      for (j = 0; j < c1; j++) {
        ma.matrix[i][j] = 0;
      }
    }
    for (i = 0; i < r2; i++) {
      for (j = 0; j < c2; j++) {
        mb.matrix[i][j] = 0;
      }
    }
    ck_assert(s21_eq_matrix(&ma, &mb) == FAILURE);
    s21_remove_matrix(&ma);
    s21_remove_matrix(&mb);
  }
  /* check correctness for two inequal matrices of the same size */
  for (t = 0; t < 3; t++) {
    int r, c, i, j;

    r = rand() % 100 + 5;
    c = rand() % 100 + 5;
    ck_assert(s21_create_matrix(r, c, &ma) == 0);
    ck_assert(s21_create_matrix(r, c, &mb) == 0);
    for (i = 0; i < r; i++) {
      for (j = 0; j < c; j++) {
        ma.matrix[i][j] = mb.matrix[i][j] = 0;
      }
    }
    mb.matrix[0][0] = 1;
    ck_assert(s21_eq_matrix(&ma, &mb) == FAILURE);
    s21_remove_matrix(&ma);
    s21_remove_matrix(&mb);
  }
  /* matrices of incorrect size should fail? */
  ma.matrix = mb.matrix = NULL;
  ma.rows = mb.rows = ma.columns = mb.columns = 10;
  ck_assert(s21_eq_matrix(&ma, &mb) == FAILURE);
  ma.matrix = mb.matrix = &tmp;
  ma.rows = mb.rows = -5;
  ma.columns = mb.columns = 5;
  ck_assert(s21_eq_matrix(&ma, &mb) == FAILURE);
  ck_assert(s21_eq_matrix(NULL, NULL) == FAILURE);
  ck_assert(s21_eq_matrix(&ma, NULL) == FAILURE);
}
END_TEST

START_TEST(test_s21_sum_matrix) {
  s21_matrix ma = MTX_INIT, mb = MTX_INIT, mr = MTX_INIT;
  int t;
  double* tmp;
  /* incorrect matrices should fail */
  ma.rows = mb.rows = 10;
  ma.columns = mb.columns = 5;
  ma.matrix = mb.matrix = NULL;
#define T(a, b, r, c) ck_assert(s21_sum_matrix((a), (b), (r)) == (c))
  T(&ma, &mb, &mr, 1);
  ma.matrix = mb.matrix = &tmp;
  ma.rows = mb.rows = -5;
  T(&ma, &mb, &mr, 1);
  T(NULL, &mb, &mr, 1);
  T(&ma, &mb, NULL, 1);
  /* adding two matrices of different sizes should fail */
  ck_assert(s21_create_matrix(10, 10, &ma) == 0);
  ck_assert(s21_create_matrix(10, 9, &mb) == 0);
  T(&ma, &mb, &mr, 2);
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mb);
  /* a successful test */
  srand(time(NULL));
  for (t = 0; t < 3; t++) {
    int r, c, i, j;
    r = rand() % 100 + 5;
    c = rand() % 100 + 5;
    ck_assert(s21_create_matrix(r, c, &ma) == 0);
    ck_assert(s21_create_matrix(r, c, &mb) == 0);
    for (i = 0; i < r; i++) {
      for (j = 0; j < c; j++) {
        ma.matrix[i][j] = i;
        mb.matrix[i][j] = j;
      }
    }
    T(&ma, &mb, &mr, 0);
    ck_assert(mr.matrix != NULL && mr.rows == ma.rows &&
              mr.columns == ma.columns);
    for (i = 0; i < r; i++) {
      for (j = 0; j < c; j++) {
        ck_assert(mr.matrix[i][j] == i + j);
      }
    }
    s21_remove_matrix(&ma);
    s21_remove_matrix(&mb);
    s21_remove_matrix(&mr);
  }
  /*
   * 1 2 3   1 0 0   2 2 3
   * 0 4 5 + 2 0 0 = 2 4 5
   * 0 0 6   3 4 1   3 4 7
   */
  ck_assert(s21_create_matrix(3, 3, &ma) == 0);
  ck_assert(s21_create_matrix(3, 3, &mb) == 0);
  ma.matrix[0][0] = mb.matrix[0][0] = mb.matrix[2][2] = 1;
  ma.matrix[0][1] = mb.matrix[1][0] = 2;
  ma.matrix[0][2] = mb.matrix[2][0] = 3;
  ma.matrix[1][0] = ma.matrix[2][0] = ma.matrix[2][1] = mb.matrix[0][1] =
      mb.matrix[0][2] = mb.matrix[1][1] = mb.matrix[1][2] = 0;
  ma.matrix[1][1] = mb.matrix[2][1] = 4;
  ma.matrix[1][2] = 5;
  ma.matrix[2][2] = 6;
  T(&ma, &mb, &mr, 0);
  ck_assert(mr.rows == 3 && mr.columns == 3);
  ck_assert(
      mr.matrix[0][0] == 2 && mr.matrix[0][1] == 2 && mr.matrix[0][2] == 3 &&
      mr.matrix[1][0] == 2 && mr.matrix[1][1] == 4 && mr.matrix[1][2] == 5 &&
      mr.matrix[2][0] == 3 && mr.matrix[2][1] == 4 && mr.matrix[2][2] == 7);
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mb);
  s21_remove_matrix(&mr);
#undef T
}
END_TEST

START_TEST(test_s21_sub_matrix) {
  s21_matrix ma = MTX_INIT, mb = MTX_INIT, mr = MTX_INIT;
  int t;
  double* tmp;
  /* incorrect matrices should fail */
  ma.rows = mb.rows = 10;
  ma.columns = mb.columns = 5;
  ma.matrix = mb.matrix = NULL;
#define T(a, b, r, c) ck_assert(s21_sub_matrix((a), (b), (r)) == (c))
  T(&ma, &mb, &mr, 1);
  ma.matrix = mb.matrix = &tmp;
  ma.rows = mb.rows = -5;
  T(&ma, &mb, &mr, 1);
  T(NULL, &mb, &mr, 1);
  T(&ma, &mb, NULL, 1);
  /* subtracting two matrices of different sizes should fail */
  ck_assert(s21_create_matrix(10, 10, &ma) == 0);
  ck_assert(s21_create_matrix(10, 9, &mb) == 0);
  T(&ma, &mb, &mr, 2);
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mb);
  /* a successful test */
  srand(time(NULL));
  for (t = 0; t < 3; t++) {
    int r, c, i, j;
    r = rand() % 100 + 5;
    c = rand() % 100 + 5;
    ck_assert(s21_create_matrix(r, c, &ma) == 0);
    ck_assert(s21_create_matrix(r, c, &mb) == 0);
    for (i = 0; i < r; i++) {
      for (j = 0; j < c; j++) {
        ma.matrix[i][j] = i;
        mb.matrix[i][j] = j;
      }
    }
    T(&ma, &mb, &mr, 0);
    ck_assert(mr.matrix != NULL && mr.rows == ma.rows &&
              mr.columns == ma.columns);
    for (i = 0; i < r; i++) {
      for (j = 0; j < c; j++) {
        ck_assert(mr.matrix[i][j] == i - j);
      }
    }
    s21_remove_matrix(&ma);
    s21_remove_matrix(&mb);
    s21_remove_matrix(&mr);
  }
#undef T
}
END_TEST

START_TEST(test_s21_mult_number) {
  s21_matrix ma = MTX_INIT, mr = MTX_INIT, mt = MTX_INIT;
  double* tmp;
  int i, j;
#define T(a, n, r, c) ck_assert(s21_mult_number((a), (n), (r)) == (c))
  /* check incorrect inputs */
  T(&ma, 10, NULL, 1);
  T(NULL, 10, &mr, 1);
  ma.matrix = NULL;
  ma.columns = ma.rows = 5;
  T(&ma, 10, &mr, 1);
  ma.matrix = &tmp;
  ma.columns = -5;
  T(&ma, 10, &mr, 1);
  /* check that A + A = A * 2 */
  srand(time(NULL));
  ck_assert(s21_create_matrix(10, 10, &ma) == 0);
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      ma.matrix[i][j] = rand() % 10000;
    }
  }
  ck_assert(s21_sum_matrix(&ma, &ma, &mt) == 0);
  T(&ma, 2, &mr, 0);
  ck_assert(s21_eq_matrix(&mt, &mr) == SUCCESS);
  s21_remove_matrix(&mt);
  s21_remove_matrix(&mr);
  /* check that A * 0 = 0 */
  T(&ma, 0, &mr, 0);
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      ck_assert(mr.matrix[i][j] == 0);
    }
  }
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mr);
  /*
   *     1 2 3   2 4 6
   * 2 x 0 4 2 = 0 8 4
   *     2 3 4   4 6 8
   */
  ck_assert(s21_create_matrix(3, 3, &ma) == 0);
  ma.matrix[0][0] = 1;
  ma.matrix[0][1] = ma.matrix[1][2] = ma.matrix[2][0] = 2;
  ma.matrix[0][2] = ma.matrix[2][1] = 3;
  ma.matrix[1][0] = 0;
  ma.matrix[1][1] = ma.matrix[2][2] = 4;
  T(&ma, 2, &mr, 0);
  ck_assert(mr.rows == 3 && mr.columns == 3);
  ck_assert(
      mr.matrix[0][0] == 2 && mr.matrix[0][1] == 4 && mr.matrix[0][2] == 6 &&
      mr.matrix[1][0] == 0 && mr.matrix[1][1] == 8 && mr.matrix[1][2] == 4 &&
      mr.matrix[2][0] == 4 && mr.matrix[2][1] == 6 && mr.matrix[2][2] == 8);
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mr);
#undef T
}
END_TEST

START_TEST(test_s21_mult_matrix) {
  s21_matrix ma = MTX_INIT, mb = MTX_INIT, mr = MTX_INIT;
  int i, j;
  double* tmp; /* just a placeholder */
#define T(a, b, r, c) ck_assert(s21_mult_matrix((a), (b), (r)) == (c))
  /* check incorrect inputs */
  T(&ma, &mb, NULL, 1);
  T(NULL, &mb, &mr, 1);
  T(&ma, NULL, &mr, 1);
  ma.matrix = mb.matrix = &tmp;
  ma.rows = -3;
  ma.columns = mb.rows = 3;
  mb.columns = 5;
  T(&ma, &mb, &mr, 1);
  /* ma.columns != mb.rows */
  ma.rows = 3;
  ma.columns = 11;
  T(&ma, &mb, &mr, 2);
  /* check that A * I = A */
  srand(time(NULL));
  ck_assert(s21_create_matrix(5, 5, &ma) == 0);
  ck_assert(s21_create_matrix(5, 5, &mb) == 0);
  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      ma.matrix[i][j] = rand() % 300;
      mb.matrix[i][j] = i == j;
    }
  }
  T(&ma, &mb, &mr, 0);
  ck_assert(s21_eq_matrix(&ma, &mr) == SUCCESS);
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mb);
  s21_remove_matrix(&mr);
  /*
   * 1 4   1 -1  1    9 11 17
   * 2 5 x 2  3  4 = 12 13 22
   * 3 6             15 15 27
   */
  ck_assert(s21_create_matrix(3, 2, &ma) == 0);
  ck_assert(s21_create_matrix(2, 3, &mb) == 0);
  ma.matrix[0][0] = mb.matrix[0][0] = mb.matrix[0][2] = 1;
  ma.matrix[0][1] = mb.matrix[1][2] = 4;
  ma.matrix[1][0] = mb.matrix[1][0] = 2;
  ma.matrix[1][1] = 5;
  ma.matrix[2][0] = mb.matrix[1][1] = 3;
  ma.matrix[2][1] = 6;
  mb.matrix[0][1] = -1;
  T(&ma, &mb, &mr, 0);
  ck_assert(mr.rows == 3 && mr.columns == 3);
  ck_assert(
      mr.matrix[0][0] == 9 && mr.matrix[0][1] == 11 && mr.matrix[0][2] == 17 &&
      mr.matrix[1][0] == 12 && mr.matrix[1][1] == 13 && mr.matrix[1][2] == 22 &&
      mr.matrix[2][0] == 15 && mr.matrix[2][1] == 15 && mr.matrix[2][2] == 27);
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mb);
  s21_remove_matrix(&mr);
#undef T
}
END_TEST

START_TEST(test_s21_transpose) {
  s21_matrix ma = MTX_INIT, mr = MTX_INIT;
  double* tmp;
#define T(a, r, c) ck_assert(s21_transpose((a), (r)) == (c))
  /* check incorrect inputs */
  T(&ma, NULL, 1);
  T(NULL, &mr, 1);
  ma.matrix = NULL;
  ma.rows = ma.columns = 3;
  T(&ma, &mr, 1);
  ma.matrix = &tmp;
  ma.rows = -3;
  T(&ma, &mr, 1);
  /* T(I) = I */
  ck_assert(s21_create_matrix(5, 5, &ma) == 0);
  s21_make_I_matrix(&ma);
  T(&ma, &mr, 0);
  ck_assert(s21_eq_matrix(&ma, &mr) == SUCCESS);
  s21_remove_matrix(&mr);
  s21_remove_matrix(&ma);
  /*
   * 1 4       1 2 3
   * 2 5 ^ T = 4 5 6
   * 3 6
   */
  ck_assert(s21_create_matrix(3, 2, &ma) == 0);
  ma.matrix[0][0] = 1;
  ma.matrix[0][1] = 4;
  ma.matrix[1][0] = 2;
  ma.matrix[1][1] = 5;
  ma.matrix[2][0] = 3;
  ma.matrix[2][1] = 6;
  T(&ma, &mr, 0);
  ck_assert(mr.rows == 2 && mr.columns == 3);
  ck_assert(mr.matrix[0][0] == 1 && mr.matrix[0][1] == 2 &&
            mr.matrix[0][2] == 3 && mr.matrix[1][0] == 4 &&
            mr.matrix[1][1] == 5 && mr.matrix[1][2] == 6);
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mr);
#undef T
}
END_TEST

START_TEST(test_s21_determinant) {
  s21_matrix ma = MTX_INIT;
  double* tmp;
  double r;
  int t, i, j;
  srand(time(NULL));
#define T(a, r, c) ck_assert(s21_determinant((a), (r)) == (c))
  /* test incorrect inputs */
  T(&ma, NULL, 1);
  T(NULL, &r, 1);
  ma.matrix = NULL;
  ma.rows = ma.columns = 3;
  T(&ma, &r, 1);
  ma.matrix = &tmp;
  ma.rows = 0;
  T(&ma, &r, 1);
  ma.rows = 2;
  T(&ma, &r, 2);
  /* generate random matrices 2x2 */
  ck_assert(s21_create_matrix(2, 2, &ma) == 0);
  for (t = 0; t < 3; t++) {
    ma.matrix[0][0] = rand() % 1000;
    ma.matrix[0][1] = rand() % 1000;
    ma.matrix[1][0] = rand() % 1000;
    ma.matrix[1][1] = rand() % 1000;
    T(&ma, &r, 0);
    ck_assert(r == ma.matrix[0][0] * ma.matrix[1][1] -
                       ma.matrix[0][1] * ma.matrix[1][0]);
  }
  s21_remove_matrix(&ma);
  /*
   * test the matrix 3x3:
   * {{1, 2, 3},
   *  {3, 2, 1},
   *  {2, 1, 3}}
   */
  ck_assert(s21_create_matrix(3, 3, &ma) == 0);
  ma.matrix[0][0] = ma.matrix[1][2] = ma.matrix[2][1] = 1;
  ma.matrix[0][1] = ma.matrix[1][1] = ma.matrix[2][0] = 2;
  ma.matrix[0][2] = ma.matrix[1][0] = ma.matrix[2][2] = 3;
  T(&ma, &r, 0);
  ck_assert(r == -12);
  s21_remove_matrix(&ma);
  /* det(I) = 1. Let's test it on I of the size 10x10 */
  ck_assert(s21_create_matrix(5, 5, &ma) == 0);
  s21_make_I_matrix(&ma);
  T(&ma, &r, 0);
  ck_assert(r == 1);
  s21_remove_matrix(&ma);
  /* test a matrix 1x1 */
  ck_assert(s21_create_matrix(1, 1, &ma) == 0);
  ma.matrix[0][0] = 5;
  T(&ma, &r, 0);
  ck_assert(r == 5);
  s21_remove_matrix(&ma);
  /*
   * test that det(
   *  {{1, 2, 3, 4, 5},
   *   {6, 7, 8, 9, 10},
   *   {11, 12, 13, 14, 15},
   *   {16, 17, 18, 19, 20},
   *   {21, 22, 23, 24, 25}}) = 0 (Wolfram Alpha says so)
   */
  ck_assert(s21_create_matrix(5, 5, &ma) == 0);
  for (i = 0, t = 1; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      ma.matrix[i][j] = t++;
    }
  }
  T(&ma, &r, 0);
  ck_assert(r == 0);
  s21_remove_matrix(&ma);
#undef T
}
END_TEST

START_TEST(test_s21_calc_complements) {
  s21_matrix ma = MTX_INIT, mr = MTX_INIT;
  double* t;

#define T(a, r, c) ck_assert(s21_calc_complements((a), (r)) == (c))
  /* check incorrect cases */
  T(NULL, &mr, 1);
  T(&ma, NULL, 1);
  ma.rows = ma.columns = 1;
  ma.matrix = &t;
  T(&ma, &mr, 2);
  /* check a matrix 3x3 */
  ck_assert(s21_create_matrix(3, 3, &ma) == 0);
  ma.matrix[0][0] = ma.matrix[2][2] = 1;
  ma.matrix[0][1] = ma.matrix[1][2] = ma.matrix[2][1] = 2;
  ma.matrix[0][2] = 3;
  ma.matrix[1][0] = 0;
  ma.matrix[1][1] = 4;
  ma.matrix[2][0] = 5;
  T(&ma, &mr, 0);
  ck_assert(mr.rows == 3 && mr.columns == 3);
  ck_assert(
      mr.matrix[0][0] == 0 && mr.matrix[0][1] == 10 && mr.matrix[0][2] == -20 &&
      mr.matrix[1][0] == 4 && mr.matrix[1][1] == -14 && mr.matrix[1][2] == 8 &&
      mr.matrix[2][0] == -8 && mr.matrix[2][1] == -2 && mr.matrix[2][2] == 4);
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mr);
#undef T
}
END_TEST

START_TEST(test_s21_inverse_matrix) {
  s21_matrix ma = MTX_INIT, mr = MTX_INIT;
  double* tmp;
#define T(a, r, c) ck_assert(s21_inverse_matrix((a), (r)) == (c))
  /* check incorrect inputs */
  T(NULL, &mr, 1);
  T(&ma, NULL, 1);
  ma.matrix = &tmp;
  ma.rows = 3;
  ma.columns = 4;
  T(&ma, &mr, 2);
  ck_assert(s21_create_matrix(1, 1, &ma) == 0);
  ma.matrix[0][0] = 0; /* det(ma) = 0 */
  T(&ma, &mr, 2);
  s21_remove_matrix(&ma);
  /*
   * 2  5  7           1   -1   1
   * 6  3  4 ^ (-1) = -38  41 -34
   * 5 -2 -3           27 -29  24
   */
  ck_assert(s21_create_matrix(3, 3, &ma) == 0);
  ma.matrix[0][0] = 2;
  ma.matrix[0][1] = ma.matrix[2][0] = 5;
  ma.matrix[0][2] = 7;
  ma.matrix[1][0] = 6;
  ma.matrix[1][1] = 3;
  ma.matrix[1][2] = 4;
  ma.matrix[2][1] = -2;
  ma.matrix[2][2] = -3;
  T(&ma, &mr, 0);
  ck_assert(mr.rows == 3 && mr.columns == 3);
  ck_assert(mr.matrix[0][0] == 1 && mr.matrix[0][1] == -1 &&
            mr.matrix[0][2] == 1 && mr.matrix[1][0] == -38 &&
            mr.matrix[1][1] == 41 && mr.matrix[1][2] == -34 &&
            mr.matrix[2][0] == 27 && mr.matrix[2][1] == -29 &&
            mr.matrix[2][2] == 24);
  s21_remove_matrix(&ma);
  s21_remove_matrix(&mr);
#undef T
}
END_TEST

Suite* s21_matrix_suite(void) {
  Suite* s = suite_create("s21_matrix");
  TCase* tc_core = tcase_create("Core");

#define M(t) tcase_add_test(tc_core, (t))
  M(test_s21_create_matrix);
  M(test_s21_eq_matrix);
  M(test_s21_sum_matrix);
  M(test_s21_sub_matrix);
  M(test_s21_mult_number);
  M(test_s21_mult_matrix);
  M(test_s21_transpose);
  M(test_s21_calc_complements);
  M(test_s21_determinant);
  M(test_s21_inverse_matrix);
#undef M
  suite_add_tcase(s, tc_core);
  return (s);
}

int main(void) {
  int number_failed;
  Suite* s;
  SRunner* sr;

  s = s21_matrix_suite();
  sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE);
}
