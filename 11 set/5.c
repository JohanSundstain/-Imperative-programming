#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <math.h>
#define SIZE 32
#define MAX 100000

uint32_t makeRandom()
{
	uint64_t num1 = rand() % RAND_MAX;
	uint64_t num2 = rand() % RAND_MAX;
	num2 <<= 15;
	uint32_t result = (num1 | num2);
	return result;
}

uint32_t random_4_bytes()
{
	uint32_t rand_value = 0;
	rand_value <<= 15;
	rand_value += rand();
	rand_value <<= 15;
	rand_value += rand();
	rand_value <<= 15;
	rand_value += rand();
	return rand_value;
}


uint32_t changeBit(uint32_t _IndexOfBit, uint32_t _RandomNum)
{
	uint32_t mask = (uint32_t)1 << _IndexOfBit;
	return (_RandomNum ^ mask);
}

uint32_t compareHash(uint32_t _OldHash, uint32_t _NewHash, uint32_t _Index)
{
	uint32_t mask = (uint32_t)1 << _Index;
	uint32_t changedBits = ((_OldHash & mask) >> _Index) ^ ((_NewHash & mask) >> _Index);
	return changedBits;
}

static uint64_t A, B, M, R, S;
uint32_t hashFunc(uint32_t x) {
	return (((A * x + B) % M) % R) / S;
}

int main() {
	srand(time(NULL));
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	scanf("%llu %llu %llu %llu %llu", &A, &B, &M, &R, &S);


	uint32_t table[SIZE][SIZE];
	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++) table[i][j] = 0;
	}

	uint32_t resFunc;
	uint32_t tmpNum = 0;
	uint32_t num;

	for (uint32_t k = 0; k < MAX; k++)
	{
		num = random_4_bytes();
		resFunc = hashFunc(num);
		for (uint32_t i = 0; i < SIZE; i++)
		{
			tmpNum = changeBit(i, num);
			for (uint32_t j = 0; j < SIZE; j++)
			{
				table[i][j] += compareHash(resFunc, hashFunc(tmpNum), j);
			}
		}
	}

	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++)
		{
			double result = ((double)table[i][j] / (double)MAX);
			printf("%3d ", lround(result * 100.0));
		}
		printf("\n");
	}

	return 0;
}