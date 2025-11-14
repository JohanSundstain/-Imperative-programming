#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define MAX 500

typedef struct {
	int len;
	unsigned arr[MAX];
} LongInt;

void m_ones(LongInt* a, LongInt* b, LongInt* c)
{
	for (int i = 0; i < MAX; i++)
	{
		a->arr[i] = 0;
		b->arr[i] = 0;
		c->arr[i] = 0;
	}
	a->len = 0;
	b->len = 0;
	c->len = 0;
}

void add(LongInt* a, LongInt* b)
{
	unsigned len_a = a->len;
	unsigned len_b = b->len;
	//int flag_c = 0;
	for (unsigned i = 0; i < len_b; i++)
	{
		b->arr[i] = a->arr[i] + b->arr[i];

		if (b->arr[i] >= 10)
		{
			b->arr[i] = b->arr[i] % 10;
			b->arr[i + 1] += 1;
			if (i + 1 == len_b) b->len++;
		}
	}
	return;
}

print_arr(LongInt* a)
{
	for (int i = a->len - 1; i >= 0; i--)
	{
		printf("%d", a->arr[i]);
	}
	printf("\n");
}

void write(LongInt* a, int n)
{
	a->arr[a->len++] = n;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	LongInt a;
	LongInt b;
	LongInt c;
	m_ones(&a, &b, &c);
	write(&a, 1);
	write(&b, 1);

	int n;
	scanf("%d\n", &n);

	for (int i = 0; i < n - 1; i++)
	{
		c = b;
		add(&a, &b);
		a = c;

	}
	print_arr(&a);
	return 0;
}