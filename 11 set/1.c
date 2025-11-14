#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct
{
	int* coll;
	int size, ptr;
}hashCell;

static hashCell* hashT;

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

int initHash(int n)
{
	int hashSize = n;//(n * 2) + 1;
	hashT = (hashCell*)malloc(sizeof(hashCell) * hashSize);
	for (int i = 0; i < hashSize; i++)
	{
		hashT[i].size = 8;
		hashT[i].ptr = 0;
		hashT[i].coll = (int*)malloc(sizeof(int) * hashT[i].size);
	}
	return hashSize;
}

void freeHash(int n)
{
	for (int i = 0; i < n; i++)
	{
		free(hashT[i].coll);
	}
	free(hashT);
}

void insertToHash(int index, int num)
{
	if (hashT[index].ptr == hashT[index].size)
	{
		hashT[index].size *= 2;
		hashT[index].coll = (int*)realloc(hashT[index].coll, sizeof(int) * hashT[index].size);
	}
	hashT[index].coll[hashT[index].ptr++] = num;
}

int isExist(int index, int num)
{
	int count = 0;
	for (int i = 0; i < hashT[index].ptr; i++)
	{
		if (num == hashT[index].coll[i])
		{
			return 1;
		}
	}
	return 0;
}

int getIndex(int key, uint32_t size)
{
	return jenkins((uint8_t*)&key, sizeof(int)) % size;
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

int main() {
	freopen("input.bin", "rb", stdin);
	freopen("output.bin", "wb", stdout);

	int n;
	fread(&n, sizeof(int), 1, stdin);
	int hashSize = initHash(n);

	int* res = (int*)calloc(n, sizeof(int));
	int count = 0;

	for (int i = 0; i < n; i++)
	{
		int num;
		fread(&num, sizeof(int), 1, stdin);
		int index = getIndex(num, hashSize);
		if (!isExist(index, num))
		{
			insertToHash(index, num);
			res[count++] = num;
		}
	}

	//printSignedIntArray(res, count, sizeof(int));

	fwrite(&count, sizeof(int), 1, stdout);
	fwrite(res, sizeof(int), count, stdout);

	freeHash(n);
	free(res);
	return 0;
}