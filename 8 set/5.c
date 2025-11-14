#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define SIZE 64

typedef unsigned char byte;
typedef unsigned short two_bytes;
typedef unsigned long long int uint64_t;

static int letter_len[10001];
static byte** alphabet;

void print(byte n)
{
	for (int i = 0; i < 8; i++)
	{
		int a = (n & ((byte)1 << i)) == 0 ? 0 : 1;
		printf("%d", a);
	}
	printf("\n");
}

int main()
{
	freopen("input.txt", "rb", stdin);
	freopen("output.txt", "wb", stdout);

	int n, len, text_len;
	fread(&n, sizeof(int), 1, stdin);
	alphabet = (byte**)malloc(sizeof(byte*) * n);


	for (int i = 0; i < n; i++)
	{
		fread(&len, sizeof(int), 1, stdin);
		alphabet[i] = (byte*)malloc(sizeof(byte) * len);
		letter_len[i] = len;
		fread(alphabet[i], sizeof(byte), len, stdin);
	}

	fread(&text_len, sizeof(int), 1, stdin);
	two_bytes* all_nums = (two_bytes*)malloc(sizeof(two_bytes) * text_len);
	fread(all_nums, sizeof(two_bytes), text_len, stdin);

	int all_bits = 0;
	int place = 0;
	for (int i = 0; i < text_len; i++)
	{
		all_bits += letter_len[all_nums[i]];
	}


	int size_bit_arr;
	if (all_bits % SIZE == 0)
	{
		size_bit_arr = all_bits / SIZE;
	}
	else
	{
		size_bit_arr = (all_bits / SIZE) + 1;
	}

	uint64_t* bit_arr = (uint64_t*)calloc(size_bit_arr, sizeof(uint64_t));

	int i = 0, j = 0;
	int ptr_bit_arr = 0;
	for (int j = 0; j < all_bits;)
	{
		for (int k = 0; k < letter_len[all_nums[i]]; k++, place++, j++)
		{
			if (place == 64)
			{
				ptr_bit_arr++;
				place = 0;
			}
			if (alphabet[all_nums[i]][k] == 1)
			{
				bit_arr[ptr_bit_arr] |= ((uint64_t)1 << place);
			}
		}
		i++;
	}
	j = 0;
	for (int i = 0; i < size_bit_arr; i++)
	{
		byte* arr = &bit_arr[i];
		for (int p = 0; p < 8 && j < all_bits; p++, j += 8)
		{
			fwrite(&arr[p], sizeof(byte), 1, stdout);
		}
	}


	for (int i = 0; i < n; i++)
	{
		free(alphabet[i]);
	}
	free(alphabet);
	free(all_nums);
	free(bit_arr);
	return 0;
}