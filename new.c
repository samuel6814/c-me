#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#define N 8

int main(int argc, char* argv[]){

	int rank, nprocs, i;
	int local_sum, total_sum, recv_buffer, send_buffer;
	local_sum = total_sum = recv_buffer = send_buffer = 0;

	int Vector[N];

	int local_len, start, end;
	local_len = start = end = 0;

	MPI_Status status;

	MPI_Init(&argc, &argv);

	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

	//populate vector
	for (i=0; i<N; i++){
	Vector[i] = i;
}

	//confirm populated vector
	for (i=0; i<N; i++){
	printf("\n rank = %d and element = %d \n", rank, Vector[i]);
}

	//Domain decomposition
	local_len = N/nprocs;

	start = rank * local_len;
	end = (rank * local_len) + (local_len - 1);

	//lets check if the domain decomposition really works
	printf("\n we have rank = %d, starting value = %d and ending value = %d \n", rank, start, end);


	//calculating the local sum value
	for (i=start; i<=end; i++){
		local_sum = local_sum + Vector[i];
}
	printf("\n rank = %d, local sum = %d\n",rank, local_sum);

	send_buffer = local_sum;

	if (rank != 0){

		MPI_Send(&send_buffer, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);

}

	else{
	total_sum = local_sum;
	for (i=1; i<=nprocs-1; i++){
	MPI_Recv(&recv_buffer, 1, MPI_INT, i, 0, MPI_COMM_WORLD, &status);
	total_sum += recv_buffer;
}


}

	printf("ProcID %d has the value %d now\n", rank, total_sum);

	MPI_Finalize();
	return 0;







}
