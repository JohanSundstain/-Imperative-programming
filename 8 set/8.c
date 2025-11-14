#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int lp32[120] = { 0 };
static int ilp32[120] = { 0 };
static int llp64[120] = { 0 };
static int lp64[120] = { 0 };
static int all_ptr = 0;
static char buff__[6000] = { 0 };

void sort_(int* arr)
{
	int right = 0, left = all_ptr - 1;
	while (right <= left)
	{
		for (int i = right; i < left; i++)
		{
			if (arr[i] < arr[i + 1])
			{
				arr[i] = arr[i + 1] + arr[i];
				arr[i + 1] = arr[i] - arr[i + 1];
				arr[i] = arr[i] - arr[i + 1];
			}
		}
		left--;

		for (int i = left; i > right; i--)
		{
			if (arr[i] > arr[i - 1])
			{
				arr[i] = arr[i - 1] + arr[i];
				arr[i - 1] = arr[i] - arr[i - 1];
				arr[i] = arr[i] - arr[i - 1];
			}
		}
		right++;
	}
}

int sum_arr(int* arr)
{
	int sum = 0;
	for (int i = 0; i < all_ptr; i++) sum += arr[i];
	return sum;
}

int nearest(int max_size, int sum)
{
	int n = 0;
	while (n < sum)
	{
		n += max_size;
	}
	return n;
}

// ptr 0
// Char 1
// short 2
// int 3
// long 4
// float 5
// int64_t 6
// double 7

int get_word(char* buff)
{
	int i = 0, j = 0;
	char type_name[16];

	while (isspace(buff[j])) j++;

	if (isalpha(buff[j]))
	{
		type_name[i++] = buff[j];
		while (isalnum(buff[j]))
		{
			j++;
			type_name[i++] = buff[j];
		}
	}
	type_name[i] = '\0';
	while (buff[j] != '\0' && buff[j] != '\n')
	{
		if (buff[j] == '*') return 0;
		j++;
	}

	buff = &buff[j];

	if (strcmp(type_name, "char ") == 0)
	{
		return 1;
	}
	if (strcmp(type_name, "short ") == 0)
	{
		return 2;
	}
	if (strcmp(type_name, "int ") == 0)
	{
		return 3;
	}
	if (strcmp(type_name, "long ") == 0)
	{
		return 4;
	}
	if (strcmp(type_name, "float ") == 0)
	{
		return 5;
	}
	if (strcmp(type_name, "int64_") == 0)
	{
		return 6;
	}
	if (strcmp(type_name, "double ") == 0)
	{
		return 7;
	}

	return -1;
}

int fget_str(char* str)
{
	int c;
	int i = 0;
	while ((c = getchar()) != '\n' && c != EOF)
	{
		str[i++] = c;
	}
	str[i] = '\0';
	if (c == EOF) return 0;
	return 1;
}

int fill_arr()
{
	while (fget_str(buff__))
	{
		int res = get_word(buff__);
		if (res == 1)
		{
			lp32[all_ptr] = 1;
			ilp32[all_ptr] = 1;
			llp64[all_ptr] = 1;
			lp64[all_ptr] = 1;
			all_ptr++;
		}
		if (res == 0)
		{
			lp32[all_ptr] = 4;
			ilp32[all_ptr] = 4;
			llp64[all_ptr] = 8;
			lp64[all_ptr] = 8;
			all_ptr++;
		}
		if (res == 2)
		{
			lp32[all_ptr] = 2;
			ilp32[all_ptr] = 2;
			llp64[all_ptr] = 2;
			lp64[all_ptr] = 2;
			all_ptr++;
		}
		if (res == 3)
		{
			lp32[all_ptr] = 2;
			ilp32[all_ptr] = 4;
			llp64[all_ptr] = 4;
			lp64[all_ptr] = 4;
			all_ptr++;
		}
		if (res == 4)
		{
			lp32[all_ptr] = 4;
			ilp32[all_ptr] = 4;
			llp64[all_ptr] = 4;
			lp64[all_ptr] = 8;
			all_ptr++;
		}
		if (res == 6)
		{
			lp32[all_ptr] = 8;
			ilp32[all_ptr] = 8;
			llp64[all_ptr] = 8;
			lp64[all_ptr] = 8;
			all_ptr++;
		}
		if (res == 7)
		{
			lp32[all_ptr] = 8;
			ilp32[all_ptr] = 8;
			llp64[all_ptr] = 8;
			lp64[all_ptr] = 8;
			all_ptr++;
		}
		if (res == 5)
		{
			lp32[all_ptr] = 4;
			ilp32[all_ptr] = 4;
			llp64[all_ptr] = 4;
			lp64[all_ptr] = 4;
			all_ptr++;
		}
	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int min_all[4] = { 0 }, max_all[4] = { 0 };
	fill_arr();
	int* buff = (int*)malloc(sizeof(int) * all_ptr);
	/*
	   +-----------------------+
	   |         LP32          |
	   +-----------------------+
	*/

	sort_(lp32);
	int max_size = lp32[0];
	int sum = sum_arr(lp32);
	min_all[0] = nearest(max_size, sum);
	for (int p = 0, i = 0, j = all_ptr - 1; j >= i; i++, j--)
	{
		if (j == i)
		{
			buff[p] = lp32[i];
			break;
		}
		buff[p++] = lp32[j];
		buff[p++] = lp32[i];
	}

	for (int i = 0; i < all_ptr - 1; i++)
	{
		if (buff[i] < buff[i + 1])
		{
			max_all[0] += buff[i + 1];
		}
		else
		{
			max_all[0] += buff[i];
		}
	}
	max_all[0] += buff[all_ptr - 1];

	max_all[0] = nearest(max_size, max_all[0]);

	/*
	   +-----------------------+
	   |         ILP32         |
	   +-----------------------+
	*/

	sort_(ilp32);
	max_size = ilp32[0];
	sum = sum_arr(ilp32);
	min_all[1] = nearest(max_size, sum);
	for (int p = 0, i = 0, j = all_ptr - 1; j >= i; i++, j--)
	{
		if (j == i)
		{
			buff[p] = ilp32[i];
			break;
		}
		buff[p++] = ilp32[j];
		buff[p++] = ilp32[i];
	}

	for (int i = 0; i < all_ptr - 1; i++)
	{
		if (buff[i] < buff[i + 1])
		{
			max_all[1] += buff[i + 1];
		}
		else
		{
			max_all[1] += buff[i];
		}
	}
	max_all[1] += buff[all_ptr - 1];

	max_all[1] = nearest(max_size, max_all[1]);

	/*
	   +-----------------------+
	   |         LLP64         |
	   +-----------------------+
	*/

	sort_(llp64);
	max_size = llp64[0];
	sum = sum_arr(llp64);
	min_all[2] = nearest(max_size, sum);
	for (int p = 0, i = 0, j = all_ptr - 1; j >= i; i++, j--)
	{
		if (j == i)
		{
			buff[p] = llp64[i];
			break;
		}
		buff[p++] = llp64[j];
		buff[p++] = llp64[i];
	}

	for (int i = 0; i < all_ptr - 1; i++)
	{
		if (buff[i] < buff[i + 1])
		{
			max_all[2] += buff[i + 1];
		}
		else
		{
			max_all[2] += buff[i];
		}
	}
	max_all[2] += buff[all_ptr - 1];

	max_all[2] = nearest(max_size, max_all[2]);

	/*
	   +-----------------------+
	   |         LP64          |
	   +-----------------------+
	*/
	sort_(lp64);
	max_size = lp64[0];
	sum = sum_arr(lp64);
	min_all[3] = nearest(max_size, sum);
	for (int p = 0, i = 0, j = all_ptr - 1; j >= i; i++, j--)
	{
		if (j == i)
		{
			buff[p] = lp64[i];
			break;
		}
		buff[p++] = lp64[j];
		buff[p++] = lp64[i];
	}

	for (int i = 0; i < all_ptr - 1; i++)
	{
		if (buff[i] < buff[i + 1])
		{
			max_all[3] += buff[i + 1];
		}
		else
		{
			max_all[3] += buff[i];
		}
	}
	max_all[3] += buff[all_ptr - 1];

	max_all[3] = nearest(max_size, max_all[3]);

	// Output
	printf("%d %d\n%d %d\n%d %d\n%d %d", min_all[0], max_all[0], min_all[1], max_all[1],
		min_all[2], max_all[2], min_all[3], max_all[3]);

	free(buff);
}