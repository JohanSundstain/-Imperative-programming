#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

inline void swap(int* a, int* b)
{
	int t = *a;
	*a = *b;
	*b = t;
}

int main()
{
	FILE* in = fopen("input.txt", "r");
	FILE* out = fopen("output.txt", "w");

	int n;
	fscanf(in, "%d\n", &n);

	int* arr = (int*)malloc(sizeof(int) * n);

	for (int i = 0; i < n; i++)
	{
		fscanf(in, "%d ", &arr[i]);
	}

	int left = 0, right = n - 1;
	while (left <= right)
	{
		for (int i = left; i < right; i++)
		{
			if (arr[i] > arr[i + 1]) swap(&arr[i], &arr[i + 1]);
		}
		right--;

		for (int i = right; i > left; i--)
		{
			if (arr[i - 1] > arr[i]) swap(&arr[i - 1], &arr[i]);
		}
		left++;
	}
	for (int i = 0; i < n; i++)
	{
		fprintf(out, "%d ", arr[i]);
	}

}


