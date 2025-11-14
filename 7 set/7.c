#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef unsigned long long int uint64_t;

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	int n;
	scanf("%d\n", &n);
	uint64_t* hex_arr = (uint64_t*)malloc(sizeof(uint64_t) * n);
	uint64_t res = 0;
	int count = 0;
	for (int i = 0; i < n; i++)
	{
		scanf("%llx\n", &hex_arr[i]);
	}
	for (int i = 0; i < n - 1; i++)
	{
		int j = i + 1;
		for (; j < n; j++)
		{
			if ((hex_arr[i] & hex_arr[j]) == 0) count++;
		}
	}
	printf("%d\n", count);
	return 0;
}