#ifndef EXAM_index_number_VECTOR_H
#define EXAM_index_number_VECTOR_H

#include <mpi.h>

double vector_vector(int m, int n, double *vecA, double *vecB);

/* Root owns full vectors; other ranks pass NULL. Uses Scatterv + Reduce. */
double vector_vector_mpi(int m, int n, double *vecA, double *vecB, MPI_Comm comm);

#endif
