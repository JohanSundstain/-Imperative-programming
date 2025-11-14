#include <stdio.h>
#include <stdlib.h>

#define abs(x) (x > 0 ? x : -x)

double sqrt(double x)
{
	double eps = 0.001;
	double S = x, a = 1, b = x;
	while (abs(a - b) > eps)
	{
		a = (a + b) / 2;
		S = S / a;
	}
	return (a + b) / 2;
}

int is_prime(int x)
{
	if (x < 2) return 0;
	for (register int i = 2; i <= (int)sqrt(x); i++)
	{
		if (x % i == 0)
		{
			return 0;
		}
	}
	return 1;
}

int main()
{
	FILE* f_in = fopen("input.txt", "r");
	FILE* f_out = fopen("output.txt", "w");

	int n, sum = 0;
	fscanf(f_in, "%d", &n);

	if (n >= 1 && n <= 10000)
	{
		if (is_prime(n))
		{
			fprintf(f_out, "YES");
		}
		else
		{
			fprintf(f_out, "NO");
		}
	}

	fclose(f_in);
	fclose(f_out);

	return 0;
}