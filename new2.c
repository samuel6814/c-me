/*
 * Copyright (C) 2001-2013 The Abdus Salam, International Centre of Theoretical Physics (ICTP)
 * Copyright (C) 2022 The National Institute for Mathemical Sciecne(NIMS), KNUST
 *
 * This file is distributed under the terms of the GNU General Public License.
 * See http://www.gnu.org/copyleft/gpl.txt
 *
 * The code was developed for the hands-on session for teaching Parallel programming in Scientific Coputing
 * The example is inspired by it's development of the MPHC program Parallel programming Hands-On Session,
 * ...and by  "Introduction to High Performance Computing for Scientists and Engineers",
 * by Georg Hager and Gerhard Wellein
 *
 * Author: Elliot Menkah(NIMS, KNUST), Peter Amoako-Yerenkyi(NIMS, KNUST), Ivan Girotto(ICTP)
 * Last update: Sept-2022
 * Email: esmenkah@knust.edu.gh, elliotsmenkah@gmail.com
 */

#include<stdio.h>
#include<stdlib.h>
#include<mpi.h>
#define N 8

int main (int argc, char* argv[] ){


    int rank, nprocs, i;

    // Initialize sums to 0 to prevent garbage values
    int local_sum = 0, Totalsum = 0, send_buffer; 

    int *vec;
    
    int local_len = 0, lowerbound = 0, upperbound = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    vec = (int *)malloc(N * sizeof(int));
    
    /*Populate Vector*/
    for (i=0; i<N;i++){
        vec[i] = i;
    }

    /*Verification */
    for (i=0; i<N;i++){
        printf("rank= %d, element=%d \n",rank, vec[i]);
    }

    /*Domain Decomposition*/
    local_len = N/nprocs;
     
    lowerbound = rank * local_len; 
    upperbound = (rank * local_len) + (local_len - 1);

    /*checks (Added newline character for cleaner output)*/
    printf("Rank = %d, Lower= %d, Upper= %d\n", rank, lowerbound, upperbound);
    
    for (i=lowerbound; i<=upperbound;i++){
        local_sum += vec[i];
    }
    printf("rank= %d, Local Sum= %d\n",rank, local_sum);


    /* buffer that would be sent */
    send_buffer = local_sum;
    
    /* MPI Call with Reduce Operation 
     * FIXED: Changed the count parameter from nprocs to 1 because we are sending 1 element
     */    
    MPI_Reduce(&send_buffer, &Totalsum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
        
    /* ranks printing total sum they have 
     * FIXED: Totalsum is only valid on the root process (rank 0)
     */
    if (rank == 0) {
        printf("ProcID %d has the Total sum value %d now\n", rank, Totalsum);
    }

    free(vec);
    MPI_Finalize();
    
    return 0;
}
