#include <stdlib.h>
#include <string.h>
#include "index_number_matrix.h"

void matrix_vector(int m, int n, double *matA, double *vecA, double *matC)
{
    int r, c;
    for (r = 0; r < m; ++r) {
        double s = 0.0;
        const double *row = matA + (long)r * n;
        for (c = 0; c < n; ++c) {
            s += row[c] * vecA[c];
        }
        matC[r] = s;
    }
}

void matrix_matrix(int m, int n, double *matA, double *matB, double *matC)
{
    int r, c, k;
    long cells = (long)m * (long)n;
    long t;
    for (t = 0; t < cells; ++t) {
        matC[t] = 0.0;
    }
    for (r = 0; r < m; ++r) {
        for (k = 0; k < n; ++k) {
            double aik = matA[(long)r * n + k];
            for (c = 0; c < n; ++c) {
                matC[(long)r * n + c] += aik * matB[(long)k * n + c];
            }
        }
    }
}

static void split_rows(int m, int nprocs, int n,
                       int *nrow, int *drow, int *nelem, int *delem)
{
    int r, base = m / nprocs, rem = m % nprocs, pos = 0;
    for (r = 0; r < nprocs; ++r) {
        nrow[r] = base + (r < rem ? 1 : 0);
        drow[r] = pos;
        nelem[r] = nrow[r] * n;
        delem[r] = pos * n;
        pos += nrow[r];
    }
}

void matrix_vector_mpi(int m, int n, double *matA, double *vecA, double *matC, MPI_Comm comm)
{
    int rank, nprocs, local_m;
    int *nrow, *drow, *nelem, *delem;
    double *locA, *vbuf, *locy;

    MPI_Comm_rank(comm, &rank);
    MPI_Comm_size(comm, &nprocs);

    nrow = (int *)malloc((size_t)nprocs * sizeof(int));
    drow = (int *)malloc((size_t)nprocs * sizeof(int));
    nelem = (int *)malloc((size_t)nprocs * sizeof(int));
    delem = (int *)malloc((size_t)nprocs * sizeof(int));
    if (!nrow || !drow || !nelem || !delem) {
        MPI_Abort(comm, 1);
    }
    split_rows(m, nprocs, n, nrow, drow, nelem, delem);
    local_m = nrow[rank];

    vbuf = (double *)malloc((size_t)n * sizeof(double));
    locA = (double *)malloc((size_t)(local_m > 0 ? local_m : 1) * (size_t)n * sizeof(double));
    locy = (double *)malloc((size_t)(local_m > 0 ? local_m : 1) * sizeof(double));
    if (!vbuf || !locA || !locy) {
        MPI_Abort(comm, 1);
    }

    if (rank == 0) {
        memcpy(vbuf, vecA, (size_t)n * sizeof(double));
    }
    MPI_Bcast(vbuf, n, MPI_DOUBLE, 0, comm);
    MPI_Scatterv(matA, nelem, delem, MPI_DOUBLE, locA, nelem[rank], MPI_DOUBLE, 0, comm);

    if (local_m > 0) {
        matrix_vector(local_m, n, locA, vbuf, locy);
    }
    MPI_Gatherv(locy, local_m, MPI_DOUBLE, matC, nrow, drow, MPI_DOUBLE, 0, comm);

    free(vbuf);
    free(locA);
    free(locy);
    free(nrow);
    free(drow);
    free(nelem);
    free(delem);
}

void matrix_matrix_mpi(int m, int n, double *matA, double *matB, double *matC, MPI_Comm comm)
{
    int rank, nprocs, local_m;
    int *nrow, *drow, *nelem, *delem;
    double *locA, *Bfull, *locC;
    size_t mat_bytes = (size_t)n * (size_t)n * sizeof(double);

    MPI_Comm_rank(comm, &rank);
    MPI_Comm_size(comm, &nprocs);

    nrow = (int *)malloc((size_t)nprocs * sizeof(int));
    drow = (int *)malloc((size_t)nprocs * sizeof(int));
    nelem = (int *)malloc((size_t)nprocs * sizeof(int));
    delem = (int *)malloc((size_t)nprocs * sizeof(int));
    if (!nrow || !drow || !nelem || !delem) {
        MPI_Abort(comm, 1);
    }
    split_rows(m, nprocs, n, nrow, drow, nelem, delem);
    local_m = nrow[rank];

    Bfull = (double *)malloc(mat_bytes);
    locA = (double *)malloc((size_t)(local_m > 0 ? local_m : 1) * (size_t)n * sizeof(double));
    locC = (double *)malloc((size_t)(local_m > 0 ? local_m : 1) * (size_t)n * sizeof(double));
    if (!Bfull || !locA || !locC) {
        MPI_Abort(comm, 1);
    }

    if (rank == 0) {
        memcpy(Bfull, matB, mat_bytes);
    }
    MPI_Bcast(Bfull, n * n, MPI_DOUBLE, 0, comm);
    MPI_Scatterv(matA, nelem, delem, MPI_DOUBLE, locA, nelem[rank], MPI_DOUBLE, 0, comm);

    if (local_m > 0) {
        matrix_matrix(local_m, n, locA, Bfull, locC);
    }
    MPI_Gatherv(locC, nelem[rank], MPI_DOUBLE, matC, nelem, delem, MPI_DOUBLE, 0, comm);

    free(Bfull);
    free(locA);
    free(locC);
    free(nrow);
    free(drow);
    free(nelem);
    free(delem);
}
