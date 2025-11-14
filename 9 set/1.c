#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>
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

int main() {
	freopen("input.txt", "rb", stdin);
	freopen("output.txt", "wb", stdout);

	int n, m;
	fread(&n, sizeof(int), 1, stdin);
	fread(&m, sizeof(int), 1, stdin);

	int* arr1 = (int*)malloc(sizeof(int) * n);
	int* arr2 = (int*)malloc(sizeof(int) * m);

	fread(arr1, sizeof(int), n, stdin);
	fread(arr2, sizeof(int), m, stdin);

	int* res = (int*)malloc(sizeof(int) * (n + m));
	int size = merge(arr1, n, arr2, m, res);
	fwrite(res, sizeof(int), size, stdout);

	free(arr1);
	free(arr2);
	free(res);
}