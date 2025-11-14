#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

double fact(double num)
{
	double res = 1;
	if (num == 0) return 1;
	for (int i = 1; i <= num; i++)
	{
		res *= i;
	}
	return res;
}

double sin_(double num, double eps)
{
	double res = 0;
	double prev;
	if (num == 0.0) return 0;

	for (int i = 0; ; i++)
	{
		prev = res;
		res += (pow(-1, i) * (pow(num, (double)2 * i + 1))) / fact(2 * i + 1);
		if (fabs(res - prev) < eps)
		{
			return res;
		}
	}
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n;
	double eps = 0.000000000001;
	double num;

	scanf("%d\n", &n);
	for (int i = 0; i < n; i++)
	{
		scanf("%lf", &num);
		printf("%0.15lf\n", sin_(num, eps));
	}
	return 0;
}