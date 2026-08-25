#include <stdio.h>
#include <stdlib.h> // Required for atoi() and malloc()

/* =========================================================
 * FUNCTION PROTOTYPES
 * Any C program is typically a collection of functions[cite: 7].
 * Variables in C must always be declared before being used[cite: 2].
 * ========================================================= */
double vector_vector(int m, int n, double *vecA, double *vecB);
void matrix_vector(int m, int n, double *matA, double *vecA, double *matC);
void matrix_matrix(int m, int n, double *matA, double *matB, double *matC);

/* =========================================================
 * MAIN EXECUTION
 * main() is the starting function. Empty parenthesis or command 
 * line arguments can be used[cite: 7].
 * ========================================================= */
int main(int argc, char *argv[]) {
    // STEP 1: Command Line Argument Parsing
    // argc counts the number of arguments. We need exactly 2: 
    // the program name and the dimension N.
    if (argc != 2) {
        printf("Usage: %s <matrix_dimension_N>\n", argv[0]);
        return 1; // Exit with an error code
    }

    // Catch dimension using a single variable N
    // atoi() converts the string argument to an integer
    int N = atoi(argv[1]);
    
    // Safety check: Ensure the dimension is a valid positive number
    if (N <= 0) {
        printf("Error: Dimension N must be a positive integer.\n");
        return 1;
    }
    
    // Setting both m and n to N to create a square matrix as requested
    int m = N;
    int n = N;

    // STEP 2: Memory Allocation
    // The address of the first element of an array is called the Base Address[cite: 8].
    // We dynamically allocate a block of memory for each array/matrix.
    
    // Allocate vectors of length 'n'
    double *vecA = (double *)malloc(n * sizeof(double));
    double *vecB = (double *)malloc(n * sizeof(double));
    double *vecC = (double *)malloc(m * sizeof(double)); // Result vector for mat-vec
    
    // Allocate square matrices of size 'm x n'
    double *matA = (double *)malloc(m * n * sizeof(double));
    double *matB = (double *)malloc(m * n * sizeof(double));
    double *matC = (double *)malloc(m * n * sizeof(double)); // Result matrix for mat-mat

    // Safety check: Ensure memory was successfully allocated
    if (vecA == NULL || vecB == NULL || vecC == NULL || 
        matA == NULL || matB == NULL || matC == NULL) {
        printf("Error: Memory allocation failed!\n");
        return 1;
    }

    // STEP 3: Initialization
    // We fill our arrays with sample data so we can test the math.
    // Arrays in C are zero indexed; the first element is at 0[cite: 6].
    for (int i = 0; i < n; i++) {
        vecA[i] = 1.0;
        vecB[i] = 2.0;
    }
    
    for (int i = 0; i < m * n; i++) {
        matA[i] = 2.0; 
        matB[i] = 3.0; 
    }

    // STEP 4: Mathematical Operations & Printing Results
    printf("--- Running Operations for Dimension %d x %d ---\n", m, n);
    
    // a. Vector-Vector Multiplication (Dot Product)
    double dot_product = vector_vector(m, n, vecA, vecB);
    printf("Vector-Vector Result (Dot Product): %.2f\n", dot_product);

    // b. Matrix-Vector Multiplication
    matrix_vector(m, n, matA, vecA, vecC);
    // Print just the first element to verify it worked without flooding the screen
    printf("Matrix-Vector Result (Index 0): %.2f\n", vecC[0]);

    // c. Matrix-Matrix Multiplication
    matrix_matrix(m, n, matA, matB, matC);
    printf("Matrix-Matrix Result (Index 0): %.2f\n", matC[0]);

    // STEP 5: Memory Cleanup
    // Always free dynamically allocated memory to prevent memory leaks!
    free(vecA);
    free(vecB);
    free(vecC);
    free(matA);
    free(matB);
    free(matC);

    return 0; // Successful execution
}

/* =========================================================
 * FUNCTION IMPLEMENTATIONS
 * Statements belonging to a function are enclosed within braces {}[cite: 7].
 * Any C statement always ends with a semi-colon ;[cite: 7].
 * ========================================================= */

// a. Vector-Vector Multiplication
double vector_vector(int m, int n, double *vecA, double *vecB) {
    double sum = 0.0;
    
    // Iterate through the vectors and multiply matching indices.
    // 'n' is the length of the vector.
    for (int i = 0; i < n; i++) {
        sum += vecA[i] * vecB[i];
    }
    return sum; // Return the final scalar value
}

// b. Matrix-Vector Multiplication
void matrix_vector(int m, int n, double *matA, double *vecA, double *matC) {
    // Loop over each row of the matrix
    for (int i = 0; i < m; i++) {
        matC[i] = 0.0; // Initialize the current result slot to 0
        
        // Loop over each column of the matrix (and element of the vector)
        for (int j = 0; j < n; j++) {
            // (i * n + j) flattens the 2D matrix coordinates into our 1D array
            matC[i] += matA[i * n + j] * vecA[j];
        }
    }
}

// c. Matrix-Matrix Multiplication
void matrix_matrix(int m, int n, double *matA, double *matB, double *matC) {
    // Loop over rows of Matrix A
    for (int i = 0; i < m; i++) {
        // Loop over columns of Matrix B
        for (int j = 0; j < n; j++) {
            
            // Initialize the current result cell to 0
            matC[i * n + j] = 0.0; 
            
            // Loop for the dot product of Row i and Column j
            for (int k = 0; k < n; k++) {
                // matA uses row i, column k -> (i * n + k)
                // matB uses row k, column j -> (k * n + j)
                matC[i * n + j] += matA[i * n + k] * matB[k * n + j];
            }
        }
    }
}


//up there is the serial implementation

//down here is the parallel implementation

#include <stdio.h>
#include <stdlib.h>
#include <mpi.h> // Includes the MPI library for parallel functions[cite: 2]

/* =========================================================
 * FUNCTION PROTOTYPES
 * In this parallel context, 'm' will often represent the 
 * LOCAL chunk size (number of rows) for each process.
 * ========================================================= */
double vector_vector(int m, int n, double *vecA, double *vecB);
void matrix_vector(int m, int n, double *matA, double *vecA, double *matC);
void matrix_matrix(int m, int n, double *matA, double *matB, double *matC);

int main(int argc, char *argv[]) {
    int rank, nprocs;
    
    // 1. Boot up the MPI parallel execution environment[cite: 2]
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs); // Total number of processors[cite: 2]
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // Unique ID for the current process[cite: 2]

    // 2. Parse the Command Line Argument
    if (argc != 2) {
        if (rank == 0) printf("Usage: mpirun -np <procs> %s <dimension_N>\n", argv[0]);
        MPI_Finalize(); 
        return 1;
    }
    int N = atoi(argv[1]);
    if (N <= 0) {
        if (rank == 0) printf("Error: N must be positive.\n");
        MPI_Finalize(); return 1;
    }

    // 3. Domain Decomposition
    // Calculate how many rows/elements each process is responsible for
    int local_len = N / nprocs; 
    int lowerbound = rank * local_len;
    
    // If N doesn't divide evenly, give the remainder to the last process
    if (rank == nprocs - 1) {
        local_len = N - lowerbound; 
    }

    /* =========================================================
     * A. VECTOR-VECTOR MULTIPLICATION
     * ========================================================= */
    if (rank == 0) printf("\n--- Starting Vector-Vector ---\n");
    
    double *local_vecA = (double *)malloc(local_len * sizeof(double));
    double *local_vecB = (double *)malloc(local_len * sizeof(double));
    
    for (int i = 0; i < local_len; i++) {
        local_vecA[i] = 1.0; 
        local_vecB[i] = 2.0; 
    }
    
    double local_dot = vector_vector(local_len, local_len, local_vecA, local_vecB);
    double global_dot = 0.0;
    MPI_Reduce(&local_dot, &global_dot, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    
    if (rank == 0) printf("FINAL RESULT (Vec-Vec): %.2f\n", global_dot);

    /* =========================================================
     * B. MATRIX-VECTOR MULTIPLICATION
     * ========================================================= */
    if (rank == 0) printf("\n--- Starting Matrix-Vector ---\n");
    
    // Allocate local Matrix A chunk (local_len rows, N columns)
    double *local_matA = (double *)malloc(local_len * N * sizeof(double));
    // Allocate the FULL Vector A to be broadcasted to all workers
    double *full_vecA  = (double *)malloc(N * sizeof(double));
    // Allocate the local result Vector C chunk
    double *local_vecC = (double *)malloc(local_len * sizeof(double));
    
    // Initialize Local Matrix A
    for (int i = 0; i < local_len * N; i++) local_matA[i] = 2.0;
    
    // Rank 0 initializes the FULL Vector A
    if (rank == 0) {
        for (int i = 0; i < N; i++) full_vecA[i] = 3.0;
    }
    
    // Broadcast the full vector to all ranks. All ranks must call this!
    MPI_Bcast(full_vecA, N, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    
    // Compute local matrix-vector multiplication
    matrix_vector(local_len, N, local_matA, full_vecA, local_vecC);
    
    // Rank 0 collects the scattered results using Send/Recv blocks[cite: 1]
    if (rank != 0) {
        // Workers send their resulting local_vecC array to Rank 0
        MPI_Send(local_vecC, local_len, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
    } else {
        double *global_vecC = (double *)malloc(N * sizeof(double));
        MPI_Status status; // Required for manual MPI_Recv[cite: 1]
        
        // Copy Rank 0's own calculations into the grand global array
        for (int i = 0; i < local_len; i++) global_vecC[i] = local_vecC[i];
        
        // Receive the chunks from the other processors[cite: 1]
        int current_offset = local_len;
        for (int p = 1; p < nprocs; p++) {
            int p_len = (p == nprocs - 1) ? (N - p * (N / nprocs)) : (N / nprocs);
            MPI_Recv(&global_vecC[current_offset], p_len, MPI_DOUBLE, p, 0, MPI_COMM_WORLD, &status);
            current_offset += p_len;
        }
        printf("FINAL RESULT (Mat-Vec Index 0): %.2f\n", global_vecC[0]);
        free(global_vecC);
    }

    /* =========================================================
     * C. MATRIX-MATRIX MULTIPLICATION
     * ========================================================= */
    if (rank == 0) printf("\n--- Starting Matrix-Matrix ---\n");
    
    // Allocate the FULL Matrix B to be broadcasted (N rows, N columns)
    double *full_matB = (double *)malloc(N * N * sizeof(double));
    // Allocate local result Matrix C chunk (local_len rows, N columns)
    double *local_matC = (double *)malloc(local_len * N * sizeof(double));
    
    // Rank 0 initializes the full Matrix B
    if (rank == 0) {
        for (int i = 0; i < N * N; i++) full_matB[i] = 4.0;
    }
    
    // Broadcast the entire Matrix B to all processes[cite: 3]
    MPI_Bcast(full_matB, N * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    
    // Compute local Matrix-Matrix multiplication
    matrix_matrix(local_len, N, local_matA, full_matB, local_matC);
    
    // Rank 0 collects the scattered matrix rows using Send/Recv blocks[cite: 1]
    if (rank != 0) {
        MPI_Send(local_matC, local_len * N, MPI_DOUBLE, 0, 1, MPI_COMM_WORLD);
    } else {
        double *global_matC = (double *)malloc(N * N * sizeof(double));
        MPI_Status status;
        
        // Rank 0 stores its own chunk
        for (int i = 0; i < local_len * N; i++) global_matC[i] = local_matC[i];
        
        // Receive the remaining matrix chunks from the workers
        int current_offset = local_len * N;
        for (int p = 1; p < nprocs; p++) {
            int p_len = (p == nprocs - 1) ? (N - p * (N / nprocs)) : (N / nprocs);
            MPI_Recv(&global_matC[current_offset], p_len * N, MPI_DOUBLE, p, 1, MPI_COMM_WORLD, &status);
            current_offset += (p_len * N);
        }
        printf("FINAL RESULT (Mat-Mat Index 0): %.2f\n", global_matC[0]);
        free(global_matC);
    }

    // 4. Memory Cleanup and Shutdown
    free(local_vecA); free(local_vecB); free(local_vecC);
    free(local_matA); free(full_vecA);
    free(local_matC); free(full_matB);
    
    MPI_Finalize(); // Shut down MPI safely[cite: 2]
    return 0;
}

/* =========================================================
 * USER-DEFINED FUNCTION IMPLEMENTATIONS
 * ========================================================= */
double vector_vector(int m, int n, double *vecA, double *vecB) {
    double sum = 0.0;
    // Iterate over the local chunks
    for (int i = 0; i < n; i++) sum += vecA[i] * vecB[i];
    return sum;
}

void matrix_vector(int m, int n, double *matA, double *vecA, double *matC) {
    // Loop over the local rows assigned to this process
    for (int i = 0; i < m; i++) {
        matC[i] = 0.0; 
        for (int j = 0; j < n; j++) {
            // Using the flattened 1D array index
            matC[i] += matA[i * n + j] * vecA[j];
        }
    }
}

void matrix_matrix(int m, int n, double *matA, double *matB, double *matC) {
    // Loop over local rows of Matrix A
    for (int i = 0; i < m; i++) {
        // Loop over full columns of Matrix B
        for (int j = 0; j < n; j++) {
            matC[i * n + j] = 0.0; 
            for (int k = 0; k < n; k++) {
                matC[i * n + j] += matA[i * n + k] * matB[k * n + j];
            }
        }
    }
}
