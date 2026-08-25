
#include<stdio.h>
#include<stdlib.h>
#include<mpi.h>
#define N 8

int main (int argc, char* argv[] ){


    int rank, nprocs, i;

    int local_sum = 0, Totalsum = 0, rcv_buff = 0, send_buffer = 0; // buff is used for receiving 

    int vec[N];
    
    int local_len = 0, lowerbound = 0, upperbound = 0;

    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    /*Populate Vector*/
    for (i=0; i<N; i++){
        vec[i] = i;
    }

    /*Verification */
    for (i=0; i<N; i++){
        printf("rank= %d, element=%d \n",rank, vec[i]);
   
    }

    /*Domain Decomposition*/
    local_len = N/nprocs ;
     
    lowerbound = rank * local_len ; 
    upperbound = (rank * local_len) + (local_len - 1);

    /*checks*/
    printf("Rank = %d, Lower, %d , Upper= %d", rank, lowerbound, upperbound);
    
     
    for (i=lowerbound; i<=upperbound; i++){
        local_sum += vec[i];
   
    }
    printf("rank= %d, Local Sum= %d\n",rank, local_sum);


    /* buffer that would be sent */
    send_buffer = local_sum;
    
    rcv_buff = 0; 
	/** All ranks send the value rankID to next rank and recieve from previous and sums it up**/
    if (rank !=0){
	    MPI_Send(&send_buffer, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
}
    // Make an else
    else{
	    Totalsum = local_sum;
        for (i=1; i <=nprocs-1; i++){
        //printf("ProcID %d sent the value %d, to procID %d \n", rank, rank, next);
            MPI_Recv(&rcv_buff, 1, MPI_INT, i, 0, MPI_COMM_WORLD, &status);

	        Totalsum +=rcv_buff;
        }
    }
        
    /* ranks printing total sum they have */
    printf("ProcID %d has the value %d now\n", rank, Totalsum);


	MPI_Finalize();
	
	return 0;
}
