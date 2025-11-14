#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#define MAX 1002
#define SUP_MAX 100000
#define TO_INT(a) ((int)a-48)
#define TO_CHAR(a) ((char)(a+48))


typedef struct {
	int len;
	char arr[MAX];
} LongInt;

struct
{
	int len;
	char arr[SUP_MAX];
} result;

void mul(LongInt* a, LongInt* b)
{
	int len_a = a->len;
	int len_b = b->len;

	int tmp = 0;
	int index_in_res = 0;
	for (register int i = len_a - 1; i >= 0; i--)
	{
		index_in_res = len_a - i - 1;
		for (register int j = len_b - 1; j >= 0; j--)
		{
			int from_res = result.arr[index_in_res] == '\0' ? 0 : TO_INT(result.arr[index_in_res]);
			tmp = (TO_INT(b->arr[j]) * TO_INT(a->arr[i])) + tmp + from_res;
			result.arr[index_in_res++] = TO_CHAR(tmp % 10);
			tmp /= 10;
		}
		while (tmp > 0)
		{
			result.arr[index_in_res++] = TO_CHAR(tmp % 10);
			tmp /= 10;
		}

	}
	result.len = index_in_res;
}

print_arr()
{
	register int i = result.len - 1;

	for (; i >= 0; i--)
	{
		printf("%c", result.arr[i]);
	}
	printf("\n");
}

void write(LongInt* a)
{
	int c;
	a->len = 0;
	while ((c = getchar()) != '\n' && c != EOF)
	{
		a->arr[a->len++] = c;
	}
	a->arr[a->len] = '\0';
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	LongInt a;
	LongInt b;

	for (int i = 0; i < SUP_MAX; i++)
	{
		result.arr[i] = '\0';
	}

	write(&a);
	write(&b);

	mul(&a, &b);

	print_arr();

	return 0;
}