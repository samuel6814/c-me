#include <stdio.h>
#include <stdlib.h>
#include <mpi.h> // Includes the MPI library for parallel functions

// Function prototype: 'n' will represent the LOCAL chunk size for each process
double vector_vector(int m, int n, double *vecA, double *vecB);

int main(int argc, char *argv[]) {
    int rank, nprocs;
    double local_sum = 0.0, global_sum = 0.0;
    
    // 1. Boot up the MPI parallel execution environment[cite: 1]
    MPI_Init(&argc, &argv);
    
    // Get total processes and the unique ID (rank) for this process[cite: 1]
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // 2. Command Line Argument Parsing (Master process checks usage)
    if (argc != 2) {
        if (rank == 0) printf("Usage: mpirun -np <procs> %s <dimension_N>\n", argv[0]);
        MPI_Finalize(); 
        return 1;
    }

    // atoi converts the string argument to an integer
    int N = atoi(argv[1]);
    int m = N; // 'm' is kept for prototype compatibility

    // 3. Domain Decomposition
    // Calculate how many array items each process is responsible for[cite: 1]
    int local_len = N / nprocs; 
    
    // 4. Local Memory Allocation
    // In MPI, processes do not share memory. Each needs its own buffers.
    double *local_vecA = (double *)malloc(local_len * sizeof(double));
    double *local_vecB = (double *)malloc(local_len * sizeof(double));

    // 5. Local Initialization
    // Each process fills its own chunk with values to calculate
    for (int i = 0; i < local_len; i++) {
        local_vecA[i] = 2.0; 
        local_vecB[i] = 3.0; 
    }

    // 6. Mathematical Computation
    // Each worker calls the math function ONLY on its local array chunk
    local_sum = vector_vector(m, local_len, local_vecA, local_vecB);
    printf("Rank %d calculated a local sum of: %.2f\n", rank, local_sum);

    // 7. Communication (Reduction)
    // MPI_Reduce automatically gathers the local_sum from all ranks, 
    // adds them together (MPI_SUM), and stores the result on Rank 0.
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    // 8. Output Results
    // Only the master process (Rank 0) prints the final aggregated answer
    if (rank == 0) {
        printf("FINAL RESULT: The global dot product is: %.2f\n", global_sum);
    }

    // 9. Memory Cleanup and Shutdown
    free(local_vecA);
    free(local_vecB);
    
    // Safely release and shut down the MPI environment
    MPI_Finalize();
    return 0;
}

// User-Defined Math Function
double vector_vector(int m, int n, double *vecA, double *vecB) {
    double dot_product = 0.0;
    
    // Loop through the local chunk and multiply matching elements
    for (int i = 0; i < n; i++) {
        dot_product += vecA[i] * vecB[i];
    }
    
    return dot_product;
}
