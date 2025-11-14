#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 8

typedef unsigned char bitword;

bitword* bitsetZero(bitword* arr, int num)
{
	int* new_arr;
	if (arr != NULL)
	{
		free(arr);
	}

	if (num < SIZE)
	{
		new_arr = (bitword*)calloc(1, sizeof(bitword));
	}
	else if (num % SIZE == 0)
	{
		new_arr = (bitword*)calloc((num / SIZE), sizeof(bitword));
	}
	else
	{
		new_arr = (bitword*)calloc((num / SIZE) + 1, sizeof(bitword));
	}

	return new_arr;
}

int bitsetGet(const bitword* arr, int idx)
{
	if (idx == 56)
	{
		printf("");
	}
	int place = idx / SIZE;
	int shift = idx % SIZE;
	return (arr[place] >> ((SIZE - 1) - shift)) & 1;
}

void bitsetSet(bitword* arr, int idx, int newval)
{
	if (idx == 8)
	{
		printf("");
	}
	bitword mask;
	int place = (idx / SIZE);
	int shift = idx % SIZE;
	if (newval == 0)
	{
		mask = ~(1 << ((SIZE - 1) - shift));
		arr[place] &= mask;
	}
	else
	{
		mask = 1 << ((SIZE - 1) - shift);
		arr[place] |= mask;
	}
}

int bitsetAny(const bitword* arr, int left, int right)
{
	if (left == 64)
	{
		printf("");
	}
	if (left == right) return 0;
	int start = left / SIZE;
	int end = (right - 1) / SIZE;
	int res = 0;
	bitword mask;

	if (start == end)
	{
		for (int i = left; i < right; i++)
		{
			res |= bitsetGet(arr, i);
		}
	}
	else
	{
		for (int i = left % SIZE, j = 0; i < SIZE; i++, j++)
		{
			res += bitsetGet(arr, left + j);
		}
		for (int i = (right - 1) % SIZE, j = 0; i >= 0; i--, j++)
		{
			res += bitsetGet(arr, (right - 1) - j);
		}
		if (res > 0) return 1;
		for (int i = start + 1; i < end; i++)
		{
			if (arr[i] > 0) return 1;
		}

	}

	return res > 0 ? 1 : 0;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	int n, op;
	int num, index;
	bitword* arr_bits = NULL;

	scanf("%d\n", &n);

	for (int i = 0; i < n; i++)
	{
		scanf("%d ", &op);
		switch (op)
		{
		case 0: scanf("%d\n", &num); arr_bits = bitsetZero(arr_bits, num); break;
		case 1: scanf("%d\n", &index); printf("%d\n", bitsetGet(arr_bits, index)); break;
		case 2: scanf("%d %d\n", &index, &num); bitsetSet(arr_bits, index, num); break;
		case 3:
			scanf("%d %d\n", &index, &num);
			if (bitsetAny(arr_bits, index, num)) printf("some\n");
			else printf("none\n");
			break;
		default: break;
		}
	}

	free(arr_bits);

}