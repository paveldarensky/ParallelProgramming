//LW3_3
#include <iostream>
#include <mpi.h>
#include <stdlib.h>
#include <cmath>
using namespace std;

int const n = 16;

int main(int argc,char **argv)
{ 

int rank,size,rc, tag = 1;

MPI_Comm comm;
rc=MPI_Init(&argc,&argv);
comm=MPI_COMM_WORLD;
MPI_Status status;
rc=MPI_Comm_size(comm,&size);
rc=MPI_Comm_rank(comm,&rank);

int kol_group = n/(int)(log2(n));
int kol_elem = (int)(log2(n));

int S = rank;
int local;
if (rank%kol_elem==0)
{
	rc = MPI_Send(&S, 1, MPI_INT, rank + 1, tag, comm);
}
else if ((rank+1)%kol_elem==0)
{
	rc = MPI_Recv(&local, 1, MPI_INT, rank - 1, tag, comm, &status);
	S += local;
	cout << "proc " << rank << ", S = " << S << "\n";
}
else
{
	rc = MPI_Recv(&local, 1, MPI_INT, rank - 1, tag, comm, &status);
	S += local;
	rc = MPI_Send(&S, 1, MPI_INT, rank + 1, tag, comm);	
}

int shift = kol_elem;
for (int level = 1; level <= (int)(log2(kol_elem)); level++) 
{
	if (((rank+1) % shift == 0) && ((rank+1)%(2*shift)!=0)) 
	{
		//cout << "level " << level << " send proc " << rank << "\n";
		rc = MPI_Send(&S, 1, MPI_INT, rank + shift, tag, comm);
	}
	else if ((rank+1)%(2*shift)==0)
	{
		//cout << "level " << level << " recv proc " << rank << "\n";
		rc = MPI_Recv(&local, 1, MPI_INT, rank - shift, tag, comm, &status);
		S += local;
		cout << "level " << level << " recv proc " << rank << "S = " << S << "\n";	
	}
	shift*=2;
}

rc=MPI_Finalize();
return 0;
}