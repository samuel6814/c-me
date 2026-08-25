#include "index_number_matrix.h"

void matrix_vector(int m, int n, double *matA, double *vecA, double *matC)
{
    int row;
    int col;

    for (row = 0; row < m; ++row) {
        const double *arow = matA + (long)row * n;
        double s = 0.0;
        for (col = 0; col < n; ++col) {
            s += arow[col] * vecA[col];
        }
        matC[row] = s;
    }
}

void matrix_matrix(int m, int n, double *matA, double *matB, double *matC)
{
    int row;
    int col;
    int kk;
    long idx;
    long ncells = (long)m * (long)n;

    for (idx = 0; idx < ncells; ++idx) {
        matC[idx] = 0.0;
    }

    /* i-k-j accumulation keeps A(i,k) hot while streaming B and C rows. */
    for (row = 0; row < m; ++row) {
        for (kk = 0; kk < n; ++kk) {
            double aik = matA[(long)row * n + kk];
            const double *brow = matB + (long)kk * n;
            double *crow = matC + (long)row * n;
            for (col = 0; col < n; ++col) {
                crow[col] += aik * brow[col];
            }
        }
    }
}
