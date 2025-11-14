#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define MAX 3000

typedef struct {
	int len;
	unsigned arr[MAX];
} LongInt;

void zeros(LongInt* a)
{
	for (register unsigned i = 0; i < MAX; i++)
	{
		a->arr[i] = 0;
	}
	a->len = 0;
}

void mul(LongInt* a, short n)
{
	int len_a = a->len;
	int tmp_a = 0;
	register int i = 0;
	for (; i < len_a; i++)
	{
		tmp_a = (a->arr[i] * n) + tmp_a;
		a->arr[i] = tmp_a % 10;
		tmp_a /= 10;
	}

	while (tmp_a > 0)
	{
		a->arr[i++] = tmp_a % 10;
		a->len++;
		tmp_a /= 10;
	}
}

print_arr(LongInt* a)
{
	register int i = a->len - 1;

	for (; i >= 0; i--)
	{
		printf("%d", a->arr[i]);
	}
	printf("\n");
}

void write(LongInt* a, unsigned n)
{
	unsigned i = 0;
	while (n > 0)
	{
		a->arr[i++] = n % 10;
		a->len++;
		n /= 10;
	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	LongInt b;
	zeros(&b);
	write(&b, 1);

	short n;
	scanf("%hu\n", &n);

	for (register short i = 1; i <= n; i++)
	{
		mul(&b, i);

	}
	print_arr(&b);

	return 0;
}