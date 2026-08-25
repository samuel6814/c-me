#include <stdlib.h>
#include "index_number_vector.h"

double vector_vector(int m, int n, double *vecA, double *vecB)
{
    double acc = 0.0;
    int i;
    (void)m;
    for (i = 0; i < n; ++i) {
        acc += vecA[i] * vecB[i];
    }
    return acc;
}

static void build_chunks(int n, int nprocs, int *counts, int *displs)
{
    int r;
    int chunk = n / nprocs;
    int extra = n % nprocs;
    int pos = 0;
    for (r = 0; r < nprocs; ++r) {
        counts[r] = chunk + (r < extra ? 1 : 0);
        displs[r] = pos;
        pos += counts[r];
    }
}

double vector_vector_mpi(int m, int n, double *vecA, double *vecB, MPI_Comm comm)
{
    int rank, nprocs, local_n;
    int *counts = NULL, *displs = NULL;
    double *la = NULL, *lb = NULL;
    double local = 0.0, global = 0.0;
    (void)m;

    MPI_Comm_rank(comm, &rank);
    MPI_Comm_size(comm, &nprocs);

    counts = (int *)malloc((size_t)nprocs * sizeof(int));
    displs = (int *)malloc((size_t)nprocs * sizeof(int));
    if (!counts || !displs) {
        MPI_Abort(comm, 1);
    }
    build_chunks(n, nprocs, counts, displs);
    local_n = counts[rank];

    la = (double *)malloc((size_t)(local_n > 0 ? local_n : 1) * sizeof(double));
    lb = (double *)malloc((size_t)(local_n > 0 ? local_n : 1) * sizeof(double));
    if (!la || !lb) {
        MPI_Abort(comm, 1);
    }

    MPI_Scatterv(vecA, counts, displs, MPI_DOUBLE, la, local_n, MPI_DOUBLE, 0, comm);
    MPI_Scatterv(vecB, counts, displs, MPI_DOUBLE, lb, local_n, MPI_DOUBLE, 0, comm);

    if (local_n > 0) {
        local = vector_vector(local_n, local_n, la, lb);
    }
    MPI_Reduce(&local, &global, 1, MPI_DOUBLE, MPI_SUM, 0, comm);

    free(la);
    free(lb);
    free(counts);
    free(displs);
    return (rank == 0) ? global : 0.0;
}
