#include <stdio.h>

#include <math.h>

#define OneThird 0.34

int main()
{
	FILE* f_in = fopen("input.txt", "r");
	FILE* f_out = fopen("output.txt", "w");

	long long int n, count = 0;

	fscanf(f_in, "%lld", &n);

	for (int i = 1; i <= pow(n, OneThird); i++)
	{
		for (int j = i; j <= pow(n, 0.5); j++)
		{
			count += n / (i * j) - j + 1 >= 0 ? n / (i * j) - j + 1 : 0;
		}
	}

	printf("%lld\n", count);
	fprintf(f_out, "%lld", count);

	fclose(f_in);
	fclose(f_out);
	return 0;
}