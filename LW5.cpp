//LW5_T1_var2
#include <iostream>
#include <mpi.h>
#include <stdlib.h>
#include <cmath>
using namespace std;

const double Nx = 100000;
const double Ny = 100000;
const double a = 0.0;
const double b = 3.0;
const double c = -1.0;
const double d = 1.0;
const double hx = (b - a)/Nx;
const double hy = (d - c)/Ny;
const double eps = 1e-6;
const double target = 40.340134379;

double f(double x, double y)
{
	return (exp(x + y))/(sin(x+y) + 1);
}

double Formula(double xj)
{
	double yi;
	double Fxj = 0.0;
	for (int i = 1; i <= Ny - 1; i++)
	{	
		yi = c + i*hy;
		Fxj += f(xj, yi);
	}
	double I = (hy/2)*(f(xj, c) + f(xj, d) + 2*Fxj);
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

double xj;
double delta = (b - a)/p;
double local_a = a + delta*rank;;
double local_b = local_a + delta;
double local_Fxj = 0.0;

//Stage #1 (for each proccess)
for (int j = 1; j <= (Nx/p) - 1; j++)
{
	xj = local_a + j*hx;
	local_Fxj += Formula(xj);	
}
double local_I = (hx/2)*(Formula(local_a) + Formula(local_b) + 2*local_Fxj);

//printf("proccess #%d, I = %.6f\n", rank, local_I);

//Stage #2 (sum all I)
double S;
int root = 0;
rc=MPI_Reduce(&local_I,&S,1,MPI_DOUBLE,MPI_SUM,root,comm);

double end = MPI_Wtime();

if (rank == 0)
{
	double delta = abs(S - target);
	double time = end - start;
	printf("target = %.10f\nI = %.10f\ndelta = %.10f\ntime = %.6f\n", target, S, delta,time);
}

rc=MPI_Finalize();
return 0;
}
