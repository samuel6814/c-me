#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

#include "index_number_vector.h"
#include "index_number_matrix.h"

static void seed_vector(double *v, int n, double offset)
{
    int i;
    for (i = 0; i < n; ++i) {
        v[i] = offset + 0.15 * (double)(i % 7) + 0.001 * (double)(i % 13);
    }
}

static void seed_matrix(double *a, int n, double offset)
{
    long k, cells = (long)n * (long)n;
    for (k = 0; k < cells; ++k) {
        a[k] = offset + 0.02 * (double)(k % 11) + 0.0005 * (double)((k / 11) % 5);
    }
}

/*
 * mpirun -np P ./index_number_parallel N MODE [outfile]
 * MODE = vv | mv | mm | all
 * Root generates full operands; other ranks receive shares only.
 */
int main(int argc, char **argv)
{
    int rank, nprocs, N;
    double *u = NULL, *v = NULL;
    double *A = NULL, *B = NULL, *C = NULL, *y = NULL;
    double t0, t1, dt, dt_max;
    double tvv = -1.0, tmv = -1.0, tmm = -1.0;
    int want_vv = 0, want_mv = 0, want_mm = 0;
    int ok_vv = 0, ok_mv = 0, ok_mm = 0;
    const char *mode, *outfile = NULL;
    FILE *fp;
    size_t vbytes, mbytes;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    if (argc < 3) {
        if (rank == 0) {
            fprintf(stderr, "Usage: %s N MODE [outfile]  MODE=vv|mv|mm|all\n", argv[0]);
        }
        MPI_Finalize();
        return 1;
    }

    N = atoi(argv[1]);
    mode = argv[2];
    if (argc >= 4) {
        outfile = argv[3];
    }
    if (N <= 0) {
        if (rank == 0) {
            fprintf(stderr, "N must be positive\n");
        }
        MPI_Finalize();
        return 1;
    }

    if (strcmp(mode, "vv") == 0) {
        want_vv = 1;
    } else if (strcmp(mode, "mv") == 0) {
        want_mv = 1;
    } else if (strcmp(mode, "mm") == 0) {
        want_mm = 1;
    } else if (strcmp(mode, "all") == 0) {
        want_vv = want_mv = want_mm = 1;
    } else {
        if (rank == 0) {
            fprintf(stderr, "Unknown MODE %s\n", mode);
        }
        MPI_Finalize();
        return 1;
    }

    vbytes = (size_t)N * sizeof(double);
    mbytes = (size_t)N * (size_t)N * sizeof(double);

    if (want_vv) {
        if (rank == 0) {
            u = (double *)malloc(vbytes);
            v = (double *)malloc(vbytes);
            if (!u || !v) {
                MPI_Abort(MPI_COMM_WORLD, 1);
            }
            seed_vector(u, N, 0.5);
            seed_vector(v, N, 1.25);
        }
        MPI_Barrier(MPI_COMM_WORLD);
        t0 = MPI_Wtime();
        (void)vector_vector_mpi(N, N, u, v, MPI_COMM_WORLD);
        t1 = MPI_Wtime();
        dt = t1 - t0;
        MPI_Reduce(&dt, &dt_max, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
        if (rank == 0) {
            tvv = dt_max;
            ok_vv = 1;
            free(u);
            free(v);
            u = v = NULL;
        }
    }

    if (want_mv) {
        if (rank == 0) {
            A = (double *)malloc(mbytes);
            u = (double *)malloc(vbytes);
            y = (double *)malloc(vbytes);
            if (!A || !u || !y) {
                MPI_Abort(MPI_COMM_WORLD, 1);
            }
            seed_matrix(A, N, 0.75);
            seed_vector(u, N, 0.5);
        }
        MPI_Barrier(MPI_COMM_WORLD);
        t0 = MPI_Wtime();
        matrix_vector_mpi(N, N, A, u, y, MPI_COMM_WORLD);
        t1 = MPI_Wtime();
        dt = t1 - t0;
        MPI_Reduce(&dt, &dt_max, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
        if (rank == 0) {
            tmv = dt_max;
            ok_mv = 1;
            free(A);
            free(u);
            free(y);
            A = u = y = NULL;
        }
    }

    if (want_mm) {
        if (rank == 0) {
            A = (double *)malloc(mbytes);
            B = (double *)malloc(mbytes);
            C = (double *)malloc(mbytes);
            if (!A || !B || !C) {
                MPI_Abort(MPI_COMM_WORLD, 1);
            }
            seed_matrix(A, N, 0.75);
            seed_matrix(B, N, 1.5);
        }
        MPI_Barrier(MPI_COMM_WORLD);
        t0 = MPI_Wtime();
        matrix_matrix_mpi(N, N, A, B, C, MPI_COMM_WORLD);
        t1 = MPI_Wtime();
        dt = t1 - t0;
        MPI_Reduce(&dt, &dt_max, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
        if (rank == 0) {
            tmm = dt_max;
            ok_mm = 1;
            free(A);
            free(B);
            free(C);
        }
    }

    if (rank == 0) {
        printf("N=%d Core=%d", N, nprocs);
        if (ok_vv) printf(" V.V/s=%.6f", tvv); else printf(" V.V/s=-");
        if (ok_mv) printf(" M.V/s=%.6f", tmv); else printf(" M.V/s=-");
        if (ok_mm) printf(" M.M/s=%.6f", tmm); else printf(" M.M/s=-");
        printf("\n");

        if (outfile) {
            fp = fopen(outfile, "a");
            if (!fp) {
                perror(outfile);
                MPI_Finalize();
                return 1;
            }
            fprintf(fp, "%d %d ", N, nprocs);
            if (ok_vv) fprintf(fp, "%.6f ", tvv); else fprintf(fp, "- ");
            if (ok_mv) fprintf(fp, "%.6f ", tmv); else fprintf(fp, "- ");
            if (ok_mm) fprintf(fp, "%.6f\n", tmm); else fprintf(fp, "-\n");
            fclose(fp);
        }
    }

    MPI_Finalize();
    return 0;
}
