#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int64_t func(int64_t a, int64_t c, int64_t i)
{
	return a + c * i;
}

int64_t bin_search_(int64_t* arr, int64_t size, int64_t element)
{
	int64_t left = 0;
	int64_t right = size - 1;
	int64_t middle = (right + left) / 2;
	while (left <= right)
	{
		if (middle - 1 < 0)
		{
			int64_t first = func(arr[0], element, 0);
			int64_t last = func(arr[1], element, 1);

			if (first <= last)
			{
				return 0;
			}
			else
			{
				return 1;
			}
		}
		if (middle + 2 > size)
		{
			int64_t first = func(arr[size - 1], element, size - 1);
			int64_t last = func(arr[size - 2], element, size - 2);

			if (first < last)
			{
				return size - 1;
			}
			else
			{
				return size - 2;
			}
		}

		int64_t next_diff = (arr[middle + 2] - arr[middle + 1]) + element;
		int64_t diff = (arr[middle + 1] - arr[middle]) + element;
		int64_t prev_diff = (arr[middle] - arr[middle - 1]) + element;

		if (diff >= 0 && prev_diff < 0)
		{
			return middle;
		}
		if (diff < 0 && next_diff >= 0)
		{
			return middle + 1;
		}
		else if (diff >= 0)
		{
			right = middle - 1;
		}
		else
		{
			left = middle + 1;
		}

		middle = (right + left) / 2;
	}


	return 0;
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int64_t n;
	scanf("%lld", &n);
	int64_t* array = (int64_t*)malloc(sizeof(int64_t) * n);

	for (int64_t i = 0; i < n; i++)
	{
		scanf("%lld", &array[i]);
	}

	int64_t tests;
	int64_t C;
	scanf("%lld", &tests);

	for (int64_t i = 0; i < tests; i++)
	{
		scanf("%lld\n", &C);
		int64_t res = bin_search_(array, n, C);
		printf("%lld\n", res);
	}

	free(array);
	return 0;
}