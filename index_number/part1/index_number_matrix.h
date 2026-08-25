#ifndef EXAM_index_number_MATRIX_H
#define EXAM_index_number_MATRIX_H

/* y = A v with A stored row-major (m rows, n cols). */
void matrix_vector(int m, int n, double *matA, double *vecA, double *matC);

/* C = A B for square row-major panels (m rows by n cols). */
void matrix_matrix(int m, int n, double *matA, double *matB, double *matC);

#endif
