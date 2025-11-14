#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


int partition(int* a, int n, int pivot)
{
	int left, right, equal;
	int* new_arr = (int*)malloc(sizeof(int) * n);
	left = 0;
	equal = 0;
	right = n - 1;
	for (int i = 0; i < n; i++)
	{
		int tmp;
		if (a[i] < pivot)
		{
			new_arr[left++] = a[i];
		}
		if (a[i] > pivot)
		{
			new_arr[right--] = a[i];
		}
		if (a[i] == pivot)
		{
			if (equal % 2 == 0)
			{
				new_arr[left++] = a[i];
			}
			else
			{
				new_arr[right--] = a[i];
			}
			equal++;
		}
	}
	for (int i = 0; i < n; i++)
	{
		a[i] = new_arr[i];
	}
	free(new_arr);
	return left;
}

int main() {
	freopen("input.txt", "rb", stdin);
	freopen("output.txt", "wb", stdout);

	int n, pivot;
	fread(&n, sizeof(int), 1, stdin);
	fread(&pivot, sizeof(int), 1, stdin);
	int* array = (int*)malloc(sizeof(int) * n);
	fread(array, sizeof(int), n, stdin);

	for (int i = 0; i < n; i++)
	{
		//printf("%d ", array[i]);
	}

	int res = partition(array, n, pivot);

	// output
	fwrite(&res, sizeof(int), 1, stdout);
	fwrite(array, sizeof(int), n, stdout);

	free(array);

	return 0;
}