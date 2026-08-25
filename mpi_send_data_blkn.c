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


int main (int argc, char* argv[] ){


    int rank, nprocs, i, num;

    int Totalsum, rcv_buff ; // buff is used for receiving 

    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    /* buffer that would be sent */
    num = rank + 2;
    
    rcv_buff = 0.0; 
	/** All ranks send the value rankID to next rank and recieve from previous and sums it up**/
    if (rank !=0 )
	    MPI_Send(&num, 1, MPI_INT, 0,0,MPI_COMM_WORLD);
    // Make an else
    if(rank == 0){ 
	    Totalsum = num;
        for (i=1; i <=nprocs-1; i++){
            MPI_Recv(&rcv_buff,1, MPI_INT,i,0,MPI_COMM_WORLD, &status);
	        Totalsum +=rcv_buff;
        }
    printf("ProcID %d has the sum value %d now\n", rank, Totalsum);
    }
        
    /* ranks printing total sum they have */


	MPI_Finalize();
	
	return 0;
}
