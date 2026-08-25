#include "index_number_vector.h"

double vector_vector(int m, int n, double *vecA, double *vecB)
{
    double acc = 0.0;
    double *pa = vecA;
    double *pb = vecB;
    double *pend;

    (void)m;
    pend = vecA + n;
    while (pa < pend) {
        acc += (*pa) * (*pb);
        ++pa;
        ++pb;
    }
    return acc;
}
