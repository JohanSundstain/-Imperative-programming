#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

//#define REHASH
typedef struct
{
	uint32_t value;
	uint32_t place;
}data;

typedef struct
{
	data* coll;
	int size, ptr;
}hashCell;

//static hash_cell* hashT;
static uint32_t hashSize = (32 * 2) + 1;
static uint32_t numberOfElements = 0;

/////////////////// hash interface ///////////////////

uint32_t jenkins(const uint8_t*, size_t);
uint32_t getIndex(int, uint32_t);
hashCell* initHash(int);
void freeHash(hashCell*, int);
hashCell* insertToHash(hashCell*, uint32_t, uint32_t, int);
hashCell* reHash(hashCell*);
int isExist(hashCell*, uint32_t, uint32_t);

/////////////////// hash implementation ///////////////////

uint32_t jenkins(const uint8_t* key, size_t len) {
	uint32_t hash = 0;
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

uint32_t getIndex(int _Key, uint32_t _Size)
{
	return jenkins((uint8_t*)&_Key, sizeof(uint32_t)) % _Size;
}

hashCell* initHash(int _Size)
{
	hashCell* hashT = (hashCell*)malloc(sizeof(hashCell) * _Size);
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

hashCell* insertToHash(hashCell* hashT, uint32_t index, uint32_t num, uint32_t place)
{
#ifdef REHASH
	numberOfElements++;
	if ((double)numberOfElements / (double)hashSize > 0.75)
	{
		hashT = reHash(hashT);
		index = getIndex(num, hashSize);
	}
#endif 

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
	uint32_t oldHashSize = hashSize;
	hashSize = (hashSize * 2) + 1;
	hashCell* newHashT = initHash(hashSize);

	uint32_t index;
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

int isExist(hashCell* hashT, uint32_t index, uint32_t num)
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

void printNum(uint32_t _Num)
{
	printf("eval %u\n", _Num);
	fflush(stdout);
}

void printAnswer(uint32_t _Num1, uint32_t _Num2)
{
	printf("answer %u %u\n", _Num1, _Num2);
	fflush(stdout);
}

int main() {
	hashSize = 200001;
	uint32_t num;
	uint32_t index;
	hashCell* hashT = initHash(hashSize);

	for (uint32_t i = 0;; i++)
	{
		printNum(i);
		scanf("%u", &num);
		index = getIndex(num, hashSize);
		int is_exist = isExist(hashT, index, num);
		if (is_exist == -1)
		{
			hashT = insertToHash(hashT, index, num, i);
		}
		else
		{
			printAnswer(is_exist, i);
			break;
		}
	}

	return 0;
}