#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 8

typedef unsigned char bitword;

static bitword ones[256];

void bitsetSet(bitword* arr, int idx, int newval);
int bitsetGet(const bitword* arr, int idx);
void bitsetSetSeg(bitword* arr, int left, int right, int newval);
int bitsetCount(const bitword* arr, int left, int right);
bitword* bitsetZero(bitword* arr, int num);

void feel_ones()
{
	for (unsigned int i = 0; i < 256; i++)
	{
		bitword c = 0, num = i;
		while (num > 0)
		{
			num &= (num - 1);
			c++;
		}
		ones[i] = c;
	}
}

void bitsetSetSeg(bitword* arr, int left, int right, int newval)
{
	if (left == right) return;
	bitword mask;
	int start = left / SIZE;
	int end = (right - 1) / SIZE;

	if (newval == 0)
	{
		if (start == end)
		{
			for (int i = left, j = 0; i < right; i++, j++)
			{
				bitsetSet(arr, left + j, 0);
			}
		}
		else
		{
			for (int i = left % SIZE, j = 0; i < SIZE; i++, j++)
			{
				bitsetSet(arr, left + j, 0);
			}
			for (int i = (right - 1) % SIZE, j = 0; i >= 0; i--, j++)
			{
				bitsetSet(arr, (right - 1) - j, 0);
			}
			for (int i = start + 1; i < end; i++)
			{
				arr[i] &= 0;
			}
		}
	}
	else
	{
		if (start == end)
		{
			for (int i = left, j = 0; i < right; i++, j++)
			{
				bitsetSet(arr, left + j, 1);
			}
		}
		else
		{
			int i = left % SIZE;
			for (int j = 0; i < SIZE; i++, j++)
			{
				bitsetSet(arr, left + j, 1);
			}
			i = (right - 1) % SIZE;
			for (int j = 0; i >= 0; i--, j++)
			{
				bitsetSet(arr, (right - 1) - j, 1);
			}
			i = start + 1;
			for (int i = start + 1; i < end; i++)
			{
				arr[i] |= 255;
			}
		}
	}

}

int bitsetCount(const bitword* arr, int left, int right)
{
	if (left == right) return 0;
	int start = left / SIZE;
	int end = (right - 1) / SIZE;
	unsigned int res = 0;

	if (start == end)
	{
		for (int i = left; i < right; i++)
		{
			res += bitsetGet(arr, i);
		}
	}
	else
	{
		int i = left % SIZE;
		for (int j = 0; i < SIZE; i++, j++)
		{
			res += bitsetGet(arr, left + j);
		}
		i = (right - 1) % SIZE;
		for (int j = 0; i >= 0; i--, j++)
		{
			res += bitsetGet(arr, (right - 1) - j);
		}
		i = start + 1;
		for (; i < end; i++)
		{
			res += ones[arr[i]];
		}

	}

	return res;
}

bitword* bitsetZero(bitword* arr, int num)
{
	bitword* new_arr;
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
	int place = idx / SIZE;
	int shift = idx % SIZE;
	return (arr[place] >> ((SIZE - 1) - shift)) & 1;
}

void bitsetSet(bitword* arr, int idx, int newval)
{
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


int main()
{
	freopen("input.txt", "r", stdin);
	//freopen("output.txt", "w", stdout);
	feel_ones();

	int n, op;
	int num, index;
	int left, right, val;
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
			scanf("%d %d %d\n", &left, &right, &val);
			bitsetSetSeg(arr_bits, left, right, val);
			break;
		case 4:
			scanf("%d %d\n", &left, &right);
			printf("%d\n", bitsetCount(arr_bits, left, right));
			break;
		default: break;
		}
	}

	free(arr_bits);

}