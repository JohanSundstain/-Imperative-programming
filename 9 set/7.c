#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

static int res_arr[300001] = { 0 };

void print_arr(int* arr, int start, int end)
{
	for (int i = start; i < end; i++)
	{
		printf("%d ", arr[i]);
	}
	printf("\n");
}

void shell_sort(int* array, int size)
{
	int step, i, j;
	int tmp;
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
	//freopen("output.txt", "w", stdout);
	int n;
	scanf("%d\n", &n);
	int* array = (int*)calloc(n, sizeof(int));
	for (int i = 0; i < n; i++)
	{
		scanf("%d", &array[i]);
	}

	shell_sort(array, n);

	int tmp = array[0];
	int count = 0;
	int i = 0;
	for (int i = 0; i < n; i++)
	{
		if (tmp != array[i])
		{
			res_arr[count++] = tmp;
			tmp = array[i];
		}
	}
	res_arr[count++] = tmp;

	printf("%d\n", count);
	for (int i = 0; i < count; i++)
	{
		printf("%d\n", res_arr[i]);
	}

	free(array);
	return 0;
}