#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef long long int int64_t;
typedef unsigned char byte;

int is_le(int n)
{
	if (n > 10000)
	{
		return 0;
	}
	return 1;
}

void swap(byte* a, byte* b)
{
	byte tmp = *a;
	*a = *b;
	*b = tmp;
}

void swap_endian(int* num)
{
	byte* arr = (byte*)num;
	swap(&arr[0], &arr[3]);
	swap(&arr[1], &arr[2]);
}

int main()
{
	freopen("input.txt", "rb", stdin);
	freopen("output.txt", "wb", stdout);

	int n;
	fread(&n, sizeof(int), 1, stdin);
	int* arr;
	int sum = 0;
	if (!is_le(n))
	{
		swap_endian(&n);
		arr = (int*)malloc(sizeof(int) * n);
		for (int i = 0; i < n; i++)
		{
			fread(&arr[i], sizeof(int), 1, stdin);
			swap_endian(&arr[i]);
			sum += arr[i];
		}
		swap_endian(&sum);
		fwrite(&sum, sizeof(int), 1, stdout);
	}
	else
	{
		arr = (int*)malloc(sizeof(int) * n);
		for (int i = 0; i < n; i++)
		{
			fread(&arr[i], sizeof(int), 1, stdin);
			sum += arr[i];
		}
		fwrite(&sum, sizeof(int), 1, stdout);
	}
	free(arr);
	return 0;
}