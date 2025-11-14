#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static uint64_t M, a, b, c;
uint64_t func(uint64_t s) {
	return (s * s * a + s * b + c) % M;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	scanf("%llu %llu %llu %llu", &M, &a, &b, &c);

	uint64_t state = 1;
	for (int i = 1; i < 2000000; i++)
	{
		state = func(state);
	}
	uint64_t tmp = state;
	int count = 0;

	while (tmp != (state = func(state)))
	{
		count++;
	}
	state = 1;
	uint64_t window = 1;
	for (int i = 1; i <= count + 1; i++)
	{
		window = func(window);
	}

	int c = 0;
	while (window != state)
	{
		c++;
		window = func(window);
		state = func(state);
	}

	printf("%d %d", c, c + count + 1);

	return 0;
}