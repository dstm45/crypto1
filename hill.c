#include <gsl/gsl_linalg.h>
#include <gsl/gsl_matrix.h>
#include <stdio.h>

int main(void) {
  gsl_matrix *a = gsl_matrix_alloc(2, 2);
  gsl_matrix_set(a, 0, 0, 4.0);
  gsl_matrix_set(a, 0, 1, 7.0);
  gsl_matrix_set(a, 1, 0, 2.0);
  gsl_matrix_set(a, 1, 1, 6.0);

  gsl_permutation *p = gsl_permutation_alloc(2);
  int signum = 0;
  gsl_linalg_LU_decomp(a, p, &signum);

  double det = gsl_linalg_LU_det(a, signum);
  printf("det(A) = %.4f\n", det);

  gsl_matrix *inv = gsl_matrix_alloc(2, 2);
  gsl_linalg_LU_invert(a, p, inv);
  printf("inv(A)[0,0] = %.4f\n", gsl_matrix_get(inv, 0, 0));

  gsl_matrix_free(inv);
  gsl_permutation_free(p);
  gsl_matrix_free(a);
  return 0;
}
