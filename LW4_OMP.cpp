//LW4_Var_4_2_OMP
#include <iostream>
#include <omp.h>
#include <stdlib.h>
#include <cmath>
using namespace std;

const double n = 400000;
const double a = 0.0;
const double b = 2.5;
const double h = (b - a) / n;
const double target = 7.294091974459;

double f(double x)
{
	return (exp(x + 0.38)) / (2 + sin(1 / (1.5 + x * x)));
}

double Formula(double local_a, double local_b, double local_n)
{
	double S = 0.0;
	for (int i = 1; i < local_n; i++)
	{
		S += f(local_a + i * h);
	}
	double I = (h / 2) * (f(local_a) + f(local_b) + 2 * S);
	return I;
}

void main()
{
	int nt = omp_get_max_threads(), k = n / nt, tid;
	double step = (b - a) / nt, local_a, local_b, local_I, S = 0.0, start = omp_get_wtime();

	#pragma omp parallel private(tid, local_a, local_b, local_I) reduction(+:S)
	{
		tid = omp_get_thread_num();
		local_a = a + step * tid;
		local_b = local_a + step;
		local_I = Formula(local_a, local_b, k);
		S += local_I;
		printf("thread #%d, local_I = %.10f\n", tid, local_I);
	}

	double end = omp_get_wtime(), time = end - start;
	printf("\ntarget = %.16f\nI = %.16f\ntime = %.6f\n", target, S, time);
}
