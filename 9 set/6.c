#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define SIZE 256

typedef unsigned int uint32_t;
typedef unsigned char byte;

typedef struct
{
	byte key[4];
	uint32_t value;
}map;

static uint32_t hist[SIZE * 4] = { 0 };
static map* arr;

void counting_sort(map* a, int place_b, int size)
{
	for (int i = size - 1; i >= 0; i--)
	{
		arr[hist[a[i].key[place_b] + (SIZE * place_b)] - 1] = a[i];
		hist[a[i].key[place_b] + (SIZE * place_b)]--;
	}
}

void radix_sort(map* a, int size)
{
	for (int i = size - 1; i >= 0; i--)
	{
		for (uint32_t byte = 0; byte < sizeof(a->key); byte++)
		{
			hist[a[i].key[byte] + SIZE * byte]++;
		}
	}

	for (int i = 1; i < SIZE; i++)
	{
		for (uint32_t byte = 0; byte < sizeof(a->key); byte++)
		{
			hist[i + SIZE * byte] += hist[i - 1 + SIZE * byte];
		}
	}

	for (int i = 0; i < 4; i++)
	{
		counting_sort(a, i, size);
		map* tmp = a;
		a = arr;
		arr = tmp;
	}

	free(arr);
}

int main() {
	freopen("input.txt", "rb", stdin);
	freopen("output.txt", "wb", stdout);

	uint32_t n;
	fread(&n, sizeof(uint32_t), 1, stdin);

	map* array = (map*)malloc(sizeof(map) * n);
	arr = (map*)malloc(sizeof(map) * n);

	fread(array, sizeof(map), n, stdin);

	radix_sort(array, n);

	fwrite(array, sizeof(map), n, stdout);

	return 0;
}