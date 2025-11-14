#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

void fill_arr(int* arr, int n)
{
	for (int i = 0; i < n; i++)
	{
		arr[i] = rand() % 100;
	}
}

void print_arr(int* arr, int start, int end)
{
	for (int i = start; i < end; i++)
	{
		printf("%d ", arr[i]);
	}
	printf("\n");
}

int partition(int* a, int* left, int* right, int pivot)
{
	while (*left <= *right)
	{
		while (a[*left] < pivot)
			(*left)++;
		while (a[*right] > pivot)
			(*right)--;
		if (*left <= *right)
		{
			int tmp = a[*left];
			a[*left] = a[*right];
			a[*right] = tmp;
			(*left)++;
			(*right)--;
		}
	}
}

void quick_sort(int* a, int start, int end)
{
	int left = start;
	int right = end;

	int pivot_idx = left + rand() % (right - left + 1);

	partition(a, &left, &right, a[pivot_idx]);

	if (start < right)
	{
		quick_sort(a, start, right);
	}
	if (end > left)
	{
		quick_sort(a, left, end);
	}
}

int main() {
	srand(time(0));
	freopen("input.txt", "rb", stdin);
	freopen("output.txt", "wb", stdout);

	int n;
	fread(&n, sizeof(int), 1, stdin);
	if (n == 0)
	{
		return 0;
	}
	int* array = (int*)malloc(sizeof(int) * n);
	fread(array, sizeof(int), n, stdin);

	quick_sort(array, 0, n - 1);

	fwrite(array, sizeof(int), n, stdout);

	free(array);
	return 0;
}