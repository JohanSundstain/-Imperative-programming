#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

static unsigned arr[15000001];
static unsigned max_len;

void  fill_sieve()
{
	for (register unsigned long long i = 0; i < max_len; i++)
	{
		arr[i] = i;
	}

	for (register unsigned long long i = 2; i <= max_len; i++)
	{
		if (arr[i] != -1)
		{
			for (register unsigned long long j = i * i; j <= max_len; j += i)
			{
				arr[j] = -1;
			}
		}
	}
}

int search(unsigned n)
{
	if (n == 0 || n == 1) return 0;
	if (n == 2) return 1;
	if (n % 2 == 0) return 0;
	if (arr[n] != -1) return 1;
	return 0;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, d;
	scanf("%d %d\n", &max_len, &d);
	fill_sieve();
	for (int i = 0; i < d; i++)
	{
		scanf("%d\n", &n);
		if (search(n))
		{
			printf("%d prime\n", n);
		}
		else
		{
			printf("%d not\n", n);
		}
	}

	return 0;
}