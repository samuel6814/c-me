#ifndef EXAM_index_number_MATRIX_H
#define EXAM_index_number_MATRIX_H

#include <mpi.h>

void matrix_vector(int m, int n, double *matA, double *vecA, double *matC);
void matrix_matrix(int m, int n, double *matA, double *matB, double *matC);

/* Row-block Scatterv of A, Bcast v, Gatherv y. Non-root: NULL global buffers. */
void matrix_vector_mpi(int m, int n, double *matA, double *vecA, double *matC, MPI_Comm comm);

/* Row-block Scatterv of A, Bcast B, Gatherv C panels. */
void matrix_matrix_mpi(int m, int n, double *matA, double *matB, double *matC, MPI_Comm comm);

#endif
