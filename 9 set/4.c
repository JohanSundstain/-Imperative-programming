#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int merge(const int* a, int ak, const int* b, int bk, int* res)
{
	int rk = ak + bk;
	int i_a = 0;
	int i_b = 0;
	for (int i = 0; i < rk;)
	{
		if (ak == i_a)
		{
			for (int j = i_b; j < bk; j++)
			{
				res[i++] = b[j];
			}
			return rk;
		}

		if (bk == i_b)
		{
			for (int j = i_a; j < ak; j++)
			{
				res[i++] = a[j];
			}
			return rk;
		}

		while (a[i_a] <= b[i_b] && i_a < ak)
		{
			res[i++] = a[i_a];
			i_a++;
		}

		while (b[i_b] <= a[i_a] && i_b < bk)
		{
			res[i++] = b[i_b];
			i_b++;
		}
	}

	return rk;
}

int* merge_sort(int* a, int left, int right)
{
	int res1_l = 0;
	int res1_r = 0;
	int res2_l = 0;
	int res2_r = 0;

	if (left == right)
	{
		return &a[left];
	}

	int mid = (left + right) / 2;

	res1_l = left; res1_r = mid;
	int* res1 = merge_sort(a, left, mid);

	res2_l = mid + 1; res2_r = right;
	int* res2 = merge_sort(a, mid + 1, right);

	int* new_arr = (int*)malloc(sizeof(int) * ((res2_r - res1_r) + (res2_l - res1_l)));
	int len = merge(res1, (res2_l - res1_l), res2, (res2_r - res1_r), new_arr);

	if ((res2_l - res1_l) >= 2)
	{
		free(res1);
	}
	if ((res2_r - res1_r) >= 2)
	{
		free(res2);
	}

	return new_arr;
}

void fill_arr(int* arr, int n)
{
	for (int i = 0; i < n; i++)
	{
		arr[i] = rand() % 1000;
	}
}

void print_arr(int* arr, int n)
{
	for (int i = 0; i < n; i++)
	{
		printf("%d\n", arr[i]);
	}
}

int main() {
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

	int* a = merge_sort(array, 0, n - 1);

	fwrite(a, sizeof(int), n, stdout);

	free(array);
	return 0;
}