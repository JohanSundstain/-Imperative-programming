#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct
{
	char name[36];
	char country[16];
	int birth;
}ActorBio;

typedef struct
{
	char name[36];
	char movie[36];
}ActorMovie;

typedef struct HashCell_s
{
	ActorBio* ptr;
	uint64_t hash;
}HashCell;

typedef struct HashTable_s
{
	struct HashCell_s* collArr;
	size_t size;
	size_t idx;
}HashTable;

HashTable* initHashTable(size_t _SizeOfHashTable)
{
	HashTable* hTable = (HashTable*)malloc(sizeof(HashTable) * _SizeOfHashTable);
	for (int i = 0; i < _SizeOfHashTable; i++)
	{
		hTable[i].collArr = NULL;
		hTable[i].idx = 0;
		hTable[i].size = 0;
	}
	return hTable;
}

HashCell* isExit(HashTable* _HTable, size_t _Index, ActorBio* _Bio)
{
	HashTable* ht = &_HTable[_Index];
	if (ht->collArr != NULL)
	{
		for (int j = 0; j < _HTable[_Index].idx; j++)
		{
			if (strcmp(ht->collArr[j].ptr->name, _Bio->name) != 0)
			{
				return NULL;
			}
		}
	}
	return 1;
}

void insertToHashTable(HashTable* _HTable, size_t _Index, uint64_t _Hash, ActorBio* _Data)
{
	HashTable* ht = &_HTable[_Index];
	if (_HTable[_Index].collArr == NULL)
	{
		ht->size = 1;
		ht->collArr = (HashCell*)malloc(sizeof(HashCell));
		ht->collArr[ht->idx].hash = _Hash;
		ht->collArr[ht->idx].ptr = _Data;
		ht->idx++;
		return;
	}

	if (ht->size == ht->idx)
	{
		ht->size *= 2;
		ht->collArr = (HashCell*)realloc(ht->collArr, sizeof(HashCell) * ht->size);
	}
	ht->collArr[ht->idx].hash = _Hash;
	ht->collArr[ht->idx].ptr = _Data;
	ht->idx++;
	return;

}

uint64_t jenkins(const uint8_t* key, size_t len) {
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

void fillActorBio(ActorBio* _Array, int _SizeOfArray, HashTable* _HTable, size_t _SizeOfHashTable)
{
	char buff[128];
	char name[36];
	char country[16];
	int year;
	int i = 0;
	for (int k = 0; k < _SizeOfArray; k++)
	{
		i = 0;
		fgets(buff, 64, stdin);
		name[i] = '\"';
		i++;
		int j = 1;
		for (; buff[i] != '\"'; i++, j++)
		{
			name[j] = buff[i];
		}
		i++;
		j++;
		name[j - 1] = '\"';
		name[j] = '\0';

		sscanf(&buff[i + 1], "%d", &year);

		while (buff[i] != '\"') i++;
		country[0] = buff[i];
		i++;
		j = 1;
		for (; buff[i] != '\"'; i++, j++)
		{
			country[j] = buff[i];
		}
		i++;
		j++;
		country[j - 1] = '\"';
		country[j] = '\0';

		strcpy(_Array[k].country, country);
		strcpy(_Array[k].name, name);
		_Array[k].birth = year;

		uint64_t hash = jenkins(name, strlen(name));
		size_t idx = hash % _SizeOfHashTable;
		insertToHashTable(_HTable, idx, hash, &_Array[k]);
	}
}

void fillActorMovie(ActorMovie* _Array, int _SizeOfArray)
{
	char name[36];
	char movie[36];
	char buff[128];
	int i;
	for (int k = 0; k < _SizeOfArray; k++)
	{
		i = 0;
		fgets(buff, 64, stdin);
		name[i] = '\"';
		i++;
		int j = 1;
		for (; buff[i] != '\"'; i++, j++)
		{
			name[j] = buff[i];
		}
		i++;
		j++;
		name[j - 1] = '\"';
		name[j] = '\0';

		while (buff[i] != '\"') i++; \

			movie[0] = buff[i];
		i++;
		j = 1;
		for (; buff[i] != '\"'; i++, j++)
		{
			movie[j] = buff[i];
		}
		i++;
		j++;
		movie[j - 1] = '\"';
		movie[j] = '\0';

		strcpy(_Array[k].movie, movie);
		strcpy(_Array[k].name, name);
	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	size_t hashSize = 20709341;
	HashTable* hTable = initHashTable(hashSize);

	int n;
	scanf("%d\n", &n);
	ActorBio* arrAB = (ActorBio*)malloc(sizeof(ActorBio) * n);
	fillActorBio(arrAB, n, hTable, hashSize);
	int m;
	scanf("%d\n", &m);
	ActorMovie* arrAM = (ActorMovie*)malloc(sizeof(ActorMovie) * m);
	fillActorMovie(arrAM, m);

	for (int i = 0; i < m; i++)
	{
		uint64_t hash = jenkins(arrAM[i].name, strlen(arrAM[i].name));
		size_t idx = hash % hashSize;
		if (hTable[idx].collArr != NULL)
		{
			HashTable* ht = &hTable[idx];
			for (int j = 0; j < ht->idx; j++)
			{
				if (strcmp(arrAM[i].name, ht->collArr[j].ptr->name) == 0)
				{
					printf("%s %d %s %s %s\n",
						ht->collArr[j].ptr->name, ht->collArr[j].ptr->birth,
						ht->collArr[j].ptr->country, arrAM[i].name, arrAM[i].movie);
				}

			}
		}
	}

	return 0;
}