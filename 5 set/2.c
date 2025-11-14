#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

double bci(int n, int k)
{
	double r = 1;
	int del = n - k;
	for (int i = k + 1; i <= n; i++)
	{
		r *= i;
		r /= del--;
	}
	return r;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	int c;
	scanf("%d\n", &c);
	int n, k;
	long double res = 0.0;

	for (int i = 0; i < c; i++)
	{
		scanf("%d %d", &n, &k);

		printf("%0.10g\n", bci(n, k));
	}
}