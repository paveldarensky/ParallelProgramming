//Cyrcle
#include <stdlib.h>
#include <mpi.h>
#include <iostream>
#include <random>
using namespace std;

int main(int argc,char **argv)
{
int rank, size, rc;
int tag=1;
int y;

MPI_Comm comm;
MPI_Status status;
rc=MPI_Init(&argc, &argv);
comm=MPI_COMM_WORLD;
rc=MPI_Comm_size(comm, &size);
rc=MPI_Comm_rank(comm, &rank);

cout <<"size = "<< size << endl;

if (rank == 0) 
{	
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> dis(0, 10);
	int x = dis(gen);

	rc=MPI_Send(&x, 1, MPI_INT, rank + 1, tag, comm);
	cout <<"Process "<< 0 <<" Send x = " << x << endl;
}

else if (rank == (size - 1))
{
	rc=MPI_Recv(&y,1,MPI_INT, rank - 1, tag, comm, &status);
	cout <<"process "<< rank <<" Recv y = " << y << endl;
}

else
{
	rc=MPI_Recv(&y,1,MPI_INT, rank - 1, tag, comm, &status);
	cout <<"process "<< rank <<" Recv y = " << y << endl;
	y++;
	rc=MPI_Send(&y, 1, MPI_INT, rank + 1, tag, comm);
}

rc=MPI_Finalize();
return 0; 
}