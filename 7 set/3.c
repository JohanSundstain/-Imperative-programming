#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long int uint64_t;

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	int n = 0;
	double p, q = 1;

	uint64_t double_bits;
	uint64_t num;

	scanf("%d\n", &n);
	for (int i = 0; i < n; i++)
	{
		scanf("%lf/%lf xor %llx\n", &p, &q, &num);
		double res = p / q;
		double_bits = *((uint64_t*)&res);
		printf("%0.15g\n", double_bits ^ num);
	}
	return 0;
}