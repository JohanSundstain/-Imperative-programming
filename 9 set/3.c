#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef long long int int32_t;


void shell_sort(int32_t* array, int size)
{
	int step, i, j;
	int32_t tmp;
	for (step = size / 2; step > 0; step /= 2)
	{
		for (i = step; i < size; i++)
		{
			for (j = i - step; j >= 0 && array[j] > array[j + step]; j -= step)
			{
				tmp = array[j];
				array[j] = array[j + step];
				array[j + step] = tmp;
			}
		}
	}
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n;
	scanf("%d\n", &n);

	int32_t* array = (int32_t*)malloc(sizeof(int32_t) * n);
	for (int i = 0; i < n; i++)
	{
		scanf("%lld", &array[i]);
	}

	if (n == 1)
	{
		printf("%lld\n", array[0]);
		free(array);
		return 0;
	}

	shell_sort(array, n);

	int32_t sum = 0;

	for (int i = 0; i < n; i++)
	{
		sum += array[i] * (n - 1 - i);
	}

	printf("%lld\n", sum);

	free(array);

	return 0;
}