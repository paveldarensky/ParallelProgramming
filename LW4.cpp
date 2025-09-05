//LW4_Var_4_2
#include <iostream>
#include <mpi.h>
#include <stdlib.h>
#include <cmath>
using namespace std;

const double n = 400000;
const double a = 0.0;
const double b = 2.5;
const double h = (b - a)/n;
const double eps = 1e-10;
const double target = 7.294091974459;

double f(double x)
{
	return (exp(x + 0.38))/(2 + sin(1/(1.5 + x*x)));
}

double Formula(double local_a, double local_b, double local_n)
{
	double S = 0.0;
	for (int i = 1; i < local_n; i++)
	{
		S += f(local_a + i*h);
	}
	double I = (h/2)*(f(local_a) + f(local_b) + 2*S);
	return I;
}

int main(int argc,char **argv)
{ 

int rank, size, rc, tag = 1;

MPI_Comm comm = MPI_COMM_WORLD;
MPI_Status status;
rc=MPI_Init(&argc,&argv);
rc=MPI_Comm_size(comm,&size);
rc=MPI_Comm_rank(comm,&rank);

int p = size;

double start = MPI_Wtime();

//Stage #1 (for each proccess)
int k = n/p;
double delta = (b - a)/p;
double local_a = a + delta*rank;
double local_b = local_a + delta;
double local_I = Formula(local_a,local_b, k);
//printf("proccess #%d, I = %.10f\n", rank, local_I);

//Stage #2 (sum all I)
double S;
int root = 0;
rc=MPI_Reduce(&local_I,&S,1,MPI_DOUBLE,MPI_SUM,root,comm);

double end = MPI_Wtime();

if (rank == 0)
{
	double delta = abs(S - target);
	double time = end - start;
	printf("target = %.16f\nI = %.16f\ndelta = %.16f\ntime = %.6f\n", target, S, delta,time);
}

rc=MPI_Finalize();
return 0;
}
