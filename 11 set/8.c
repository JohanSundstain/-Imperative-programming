#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

typedef struct DataCell_s
{
	uint64_t hash;
	struct DataCell_s* next;
	int colour;
}dataCell;

typedef struct HashCell_s
{
	dataCell* begin;
	dataCell* currElement;
	int count;
}hashCell;

static size_t hashSize;
static const uint64_t base = 31;
static const uint64_t prime = 18446744073709551557;
static uint64_t* powers;
static uint64_t* prfxes;

hashCell* initHashTable(int _Size)
{
	hashCell* hashT = (hashCell*)malloc(sizeof(hashCell) * _Size);
	for (int i = 0; i < _Size; i++)
	{
		hashT[i].currElement = NULL;
		hashT[i].begin = NULL;
		hashT[i].count = 0;
	}
	return hashT;
}

hashCell* insetIntoHashTable(hashCell* _HashT, size_t _Index, int _Colour, uint64_t _Hash)
{
	_HashT[_Index].count++;
	if (_HashT[_Index].begin == NULL)
	{
		_HashT[_Index].begin = (dataCell*)malloc(sizeof(dataCell));
		_HashT[_Index].begin->colour = _Colour;
		_HashT[_Index].begin->hash = _Hash;
		_HashT[_Index].begin->next = NULL;
		_HashT[_Index].currElement = _HashT[_Index].begin;
		return _HashT;
	}

	_HashT[_Index].currElement->next = (dataCell*)malloc(sizeof(dataCell));
	_HashT[_Index].currElement = _HashT[_Index].currElement->next;
	_HashT[_Index].currElement->colour = _Colour;
	_HashT[_Index].currElement->hash = _Hash;
	_HashT[_Index].currElement->next = NULL;
	return _HashT;
}

void freeHashTable(hashCell* _HashT, int _Size)
{
	for (int i = 0; i < _Size; i++)
	{
		if (_HashT[i].begin != NULL)
		{
			dataCell* tmp;
			dataCell* curr = _HashT[i].begin;
			while (curr != NULL)
			{
				tmp = curr;
				curr = curr->next;
				free(tmp);
			}
		}
	}
	free(_HashT);
}

inline getByHash(dataCell* _BeginList, uint64_t _Hash)
{
	register dataCell* curr = _BeginList;
	while (curr != NULL)
	{
		if (curr->hash == _Hash)
		{
			return curr->colour;
		}
		curr = curr->next;
	}
}

int isExist(hashCell* _HashT, size_t _Index, size_t _Size, uint64_t _Hash)
{
	if (_HashT[_Index].begin != NULL)
	{
		dataCell* curr = _HashT[_Index].begin;
		while (curr != NULL)
		{
			if (curr->hash == _Hash)
			{
				return curr->colour;
			}
			curr = curr->next;
		}
	}
	return -1;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	size_t n, b;
	scanf("%u %u\n", &n, &b);

	hashSize = 14532019;
	hashCell* hashT = initHashTable(hashSize);

	char* str = (char*)malloc(sizeof(char) * (n + 1));
	fgets(str, n + 1, stdin);

	powers = (uint64_t*)malloc(sizeof(uint64_t) * n);
	prfxes = (uint64_t*)malloc(sizeof(uint64_t) * n);

	powers[0] = 1;
	powers[0] = 1;
	prfxes[0] = (str[0] - 'a' + 1);

	int colour = 0;
	for (int i = 1; i < n; i++)
	{
		powers[i] = (powers[i - 1] * base);
		prfxes[i] = powers[i] * (str[i] - 'a' + 1);
		prfxes[i] += prfxes[i - 1];
	}

	for (size_t i = 0; i < n - b + 1; ++i)
	{
		uint64_t curH = prfxes[i + b - 1];
		if (i)  curH -= prfxes[i - 1];
		curH = (curH * powers[n - i - 1]);
		size_t index = curH % hashSize;
		int exist = isExist(hashT, index, hashSize, curH);
		if (exist == -1)
		{
			insetIntoHashTable(hashT, index, colour++, curH);
		}
		if (hashT[index].count == 1) printf("%d ", hashT[index].begin->colour);
		else
		{
			printf("%d ", getByHash(hashT[index].begin, curH));
		}

	}

	freeHashTable(hashT, hashSize);
	free(str);
	free(powers);
	free(prfxes);
	return 0;
}

