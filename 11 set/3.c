#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/////////////////// data structures ///////////////////

typedef struct
{
	uint64_t value;
	int place;
}data;

typedef struct
{
	data* coll;
	int size, ptr;
}hashCell;

//static hash_cell* hashT;
static uint64_t hashSize = (32 * 2) + 1;
static uint64_t numberOfElements = 0;

/////////////////// hash interface ///////////////////

uint32_t jenkins(const uint8_t*, size_t);
uint64_t getIndex(int, uint64_t);
hashCell* initHash(int);
void freeHash(hashCell*, int);
hashCell* insertToHash(hashCell*, uint64_t, uint64_t, int);
hashCell* reHash(hashCell*);
int isExist(hashCell*, uint64_t, uint64_t);

/////////////////// hash implementation ///////////////////

uint32_t jenkins(const uint8_t* key, size_t len) {
	uint64_t hash = 0;
	for (size_t i = 0; i < len; i++) {
		hash += key[i];
		hash += hash << 10;
		hash ^= hash >> 6;
	}
	hash += hash << 3;
	hash ^= hash >> 11;
	hash += hash << 15;
	return hash;
}

uint64_t getIndex(int key, uint64_t size)
{
	return jenkins((uint8_t*)&key, sizeof(uint64_t)) % size;
}

hashCell* initHash(int n)
{
	int size = n;
	hashCell* hashT = (hashCell*)malloc(sizeof(hashCell) * size);
	for (int i = 0; i < hashSize; i++)
	{
		hashT[i].size = 0;
		hashT[i].ptr = 0;
		hashT[i].coll = NULL;
	}
	return hashT;
}

void freeHash(hashCell* hashT, int n)
{
	for (int i = 0; i < n; i++)
	{
		if (hashT[i].ptr != 0)
		{
			free(hashT[i].coll);
		}
	}
	free(hashT);
}

hashCell* insertToHash(hashCell* hashT, uint64_t index, uint64_t num, int place)
{
	numberOfElements++;
	if ((double)numberOfElements / (double)hashSize > 0.75)
	{
		hashT = reHash(hashT);
		index = getIndex(num, hashSize);
	}

	if (hashT[index].coll == NULL)
	{
		hashT[index].size = 1;
		hashT[index].coll = (data*)malloc(sizeof(data) * hashT[index].size);
		hashT[index].coll[hashT[index].ptr].value = num;
		hashT[index].coll[hashT[index].ptr].place = place;
		hashT[index].ptr++;
		return hashT;
	}

	if (hashT[index].ptr == hashT[index].size)
	{
		hashT[index].size *= 2;
		hashT[index].coll = (data*)realloc(hashT[index].coll, sizeof(data) * hashT[index].size);
	}
	hashT[index].coll[hashT[index].ptr].value = num;
	hashT[index].coll[hashT[index].ptr].place = place;
	hashT[index].ptr++;

	return hashT;
}

hashCell* reHash(hashCell* hashT)
{
	numberOfElements = 0;
	uint64_t oldHashSize = hashSize;
	hashSize = (hashSize * 2) + 1;
	hashCell* newHashT = initHash(hashSize);

	uint64_t index;
	for (int i = 0; i < oldHashSize; i++)
	{
		if (hashT[i].ptr > 0)
		{
			for (int j = 0; j < hashT[i].ptr; j++)
			{
				index = getIndex(hashT[i].coll[j].value, hashSize);
				insertToHash(newHashT, index, hashT[i].coll[j].value, hashT[i].coll[j].place);
			}
		}
	}

	freeHash(hashT, oldHashSize);

	return newHashT;
}

int isExist(hashCell* hashT, uint64_t index, uint64_t num)
{
	int count = 0;
	for (int i = 0; i < hashT[index].ptr; i++)
	{
		if (num == hashT[index].coll[i].value)
		{
			return hashT[index].coll[i].place;
		}
	}
	return -1;
}

void printSignedIntArray(const void* ptrArray_, size_t numberOfAllElements_, size_t sizeOfOneElement_)
{
	switch (sizeOfOneElement_)
	{
	case 2:
		for (size_t i = 0; i < numberOfAllElements_; i++)
		{
			printf("%h ", ((short*)ptrArray_)[i]);
		}
		printf("\n");
		break;
	case 4:
		for (size_t i = 0; i < numberOfAllElements_; i++)
		{
			printf("%d ", ((int*)ptrArray_)[i]);
		}
		printf("\n");
		break;
	case 8:
		for (size_t i = 0; i < numberOfAllElements_; i++)
		{
			printf("%lld ", ((long long int*)ptrArray_)[i]);
		}
		printf("\n");
		break;
	default:
		break;
	}
}
////////////////////////////////////////////
static uint64_t a, b, c, M;

uint64_t func(uint64_t s) {
	return (s * s * a + s * b + c) % M;
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	scanf("%llu\n%llu %llu %llu", &M, &a, &b, &c);

	hashCell* hashT = initHash(hashSize);
	uint64_t state = 1;
	int count = 1;
	int left;
	uint64_t index = getIndex(state, hashSize);
	hashT = insertToHash(hashT, index, state, 0);

	while (1)
	{
		state = func(state);
		index = getIndex(state, hashSize);
		left = isExist(hashT, index, state);
		if (left == -1)
		{
			hashT = insertToHash(hashT, index, state, count);
		}
		else
		{
			printf("%d %d\n", left, count);
			break;
		}
		count++;
	}

	freeHash(hashT, hashSize);
	return 0;
}