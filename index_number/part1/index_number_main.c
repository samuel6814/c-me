#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "index_number_vector.h"
#include "index_number_matrix.h"

/* Monotonic wall seconds (not CPU time). */
static double wall_seconds(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + 1.0e-9 * (double)ts.tv_nsec;
}

/* Deterministic fill distinct from the sibling exam pattern. */
static void seed_vector(double *v, int len, double offset)
{
    int i;
    for (i = 0; i < len; ++i) {
        v[i] = offset + 0.15 * (double)(i % 7) + 0.001 * (double)(i % 13);
    }
}

static void seed_matrix(double *a, int rows, int cols, double offset)
{
    long k;
    long cells = (long)rows * (long)cols;
    for (k = 0; k < cells; ++k) {
        a[k] = offset + 0.02 * (double)(k % 11) + 0.0005 * (double)((k / 11) % 5);
    }
}

static size_t bytes_mem_available(void)
{
    FILE *fp = fopen("/proc/meminfo", "r");
    char tag[64];
    unsigned long kib = 0;
    size_t out = 0;

    if (!fp) {
        return 0;
    }
    while (fscanf(fp, "%63s %lu %*s\n", tag, &kib) == 2) {
        if (strcmp(tag, "MemAvailable:") == 0) {
            out = (size_t)kib * 1024ULL;
            break;
        }
    }
    fclose(fp);
    return out;
}

/* Refuse if request would exceed ~75% of MemAvailable. */
static int can_allocate(size_t need)
{
    size_t avail = bytes_mem_available();
    if (avail == 0) {
        return 1;
    }
    return need < (avail * 3) / 4;
}

static void print_dash_or(double t, int ok, const char *label)
{
    if (ok) {
        printf(" %s=%.6f", label, t);
    } else {
        printf(" %s=-", label);
    }
}

/*
 * ./index_number_serial N [outfile]
 * Appends one Table-1 line when outfile is provided.
 */
int main(int argc, char **argv)
{
    int N, dim;
    double *u = NULL, *v = NULL;
    double *A = NULL, *B = NULL, *C = NULL, *y = NULL;
    double t_start, t_stop;
    double tvv = -1.0, tmv = -1.0, tmm = -1.0;
    int have_vv = 0, have_mv = 0, have_mm = 0;
    size_t nbytes_vec, nbytes_mat;
    const char *outpath = NULL;
    FILE *out;
    double unused;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s N [outfile]\n", argv[0]);
        return 1;
    }
    N = atoi(argv[1]);
    if (N <= 0) {
        fprintf(stderr, "N must be positive\n");
        return 1;
    }
    dim = N;
    if (argc >= 3) {
        outpath = argv[2];
    }

    nbytes_vec = (size_t)N * sizeof(double);
    nbytes_mat = (size_t)N * (size_t)N * sizeof(double);

    u = (double *)malloc(nbytes_vec);
    v = (double *)malloc(nbytes_vec);
    if (u && v) {
        seed_vector(u, N, 0.5);
        seed_vector(v, N, 1.25);
        t_start = wall_seconds();
        unused = vector_vector(dim, dim, u, v);
        t_stop = wall_seconds();
        tvv = t_stop - t_start;
        have_vv = 1;
        (void)unused;
    }
    free(u);
    free(v);

    if (can_allocate(nbytes_mat + 2 * nbytes_vec)) {
        A = (double *)malloc(nbytes_mat);
        u = (double *)malloc(nbytes_vec);
        y = (double *)malloc(nbytes_vec);
        if (A && u && y) {
            seed_matrix(A, dim, dim, 0.75);
            seed_vector(u, N, 0.5);
            t_start = wall_seconds();
            matrix_vector(dim, dim, A, u, y);
            t_stop = wall_seconds();
            tmv = t_stop - t_start;
            have_mv = 1;
        }
        free(A);
        free(u);
        free(y);
        A = u = y = NULL;
    } else {
        fprintf(stderr, "N=%d: skip MV (memory guard)\n", N);
    }

    if (can_allocate(3 * nbytes_mat)) {
        A = (double *)malloc(nbytes_mat);
        B = (double *)malloc(nbytes_mat);
        C = (double *)malloc(nbytes_mat);
        if (A && B && C) {
            seed_matrix(A, dim, dim, 0.75);
            seed_matrix(B, dim, dim, 1.5);
            t_start = wall_seconds();
            matrix_matrix(dim, dim, A, B, C);
            t_stop = wall_seconds();
            tmm = t_stop - t_start;
            have_mm = 1;
        }
        free(A);
        free(B);
        free(C);
    } else {
        fprintf(stderr, "N=%d: skip MM (memory guard)\n", N);
    }

    printf("N=%d Core=1", N);
    print_dash_or(tvv, have_vv, "V.V/s");
    print_dash_or(tmv, have_mv, "M.V/s");
    print_dash_or(tmm, have_mm, "M.M/s");
    printf("\n");

    if (outpath) {
        out = fopen(outpath, "a");
        if (!out) {
            perror(outpath);
            return 1;
        }
        fprintf(out, "%d 1 ", N);
        if (have_vv) fprintf(out, "%.6f ", tvv); else fprintf(out, "- ");
        if (have_mv) fprintf(out, "%.6f ", tmv); else fprintf(out, "- ");
        if (have_mm) fprintf(out, "%.6f\n", tmm); else fprintf(out, "-\n");
        fclose(out);
    }
    return 0;
}
