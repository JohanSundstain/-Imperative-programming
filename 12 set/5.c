#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef (*CmpFunction)(const void*, const void*);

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

void fillActorBio(ActorBio* _Array, int _SizeOfArray)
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

int cmp(const void* _ObjFirts, const void* _ObjSecond)
{
	const ActorBio* firstObj = (ActorBio*)_ObjFirts;
	const ActorBio* secondObj = (ActorBio*)_ObjSecond;

	return strcmp(firstObj->name, secondObj->name);
}

int32_t cmpBSearch(const void* _ObjFirst, const void* _ObjSecond)
{
	const ActorBio* firstObj = (ActorBio*)_ObjFirst;
	const ActorMovie* secondObj = (ActorMovie*)_ObjSecond;
	return strcmp(firstObj->name, secondObj->name);
}

int32_t bSearchMax(const void* _Array, size_t _NumberOfElements, size_t _SizeOfOneElement,
	const void* _Element, CmpFunction func)
{
	int32_t left = 0;
	int32_t right = _NumberOfElements - 1;
	int32_t middle;
	while (left <= right)
	{
		middle = left + (right - left) / 2;
		int32_t resFunc = func((uint8_t*)_Array + (middle * _SizeOfOneElement), _Element);
		int32_t next;
		if (middle == _SizeOfOneElement - 1)
		{
			next = -1;
		}
		else
		{
			next = func((uint8_t*)_Array + ((middle + 1) * _SizeOfOneElement), _Element);
		}

		if (resFunc == 0 && next != 0)
		{
			return middle;
		}
		if (resFunc > 0)
		{
			right = middle - 1;
		}
		else
		{
			left = middle + 1;
		}
	}
	return -1;
}

int32_t bSearchMin(const void* _Array, size_t _NumberOfElements, size_t _SizeOfOneElement,
	const void* _Element, CmpFunction func)
{
	int32_t left = 0;
	int32_t right = _NumberOfElements - 1;
	int32_t middle;
	while (left <= right)
	{
		middle = left + (right - left) / 2;
		int32_t resFunc = func((uint8_t*)_Array + (middle * _SizeOfOneElement), _Element);
		int32_t prev;
		if (middle == 0)
		{
			prev = -1;
		}
		else
		{
			prev = func((uint8_t*)_Array + ((middle - 1) * _SizeOfOneElement), _Element);
		}
		if (resFunc == 0 && prev != 0)
		{
			return middle;
		}
		if (resFunc < 0)
		{
			left = middle + 1;
		}
		else
		{
			right = middle - 1;
		}
	}
	return -1;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n;
	scanf("%d\n", &n);
	ActorBio* arrAB = (ActorBio*)malloc(sizeof(ActorBio) * n);
	fillActorBio(arrAB, n);
	int m;
	scanf("%d\n", &m);
	ActorMovie* arrAM = (ActorMovie*)malloc(sizeof(ActorMovie) * m);
	fillActorMovie(arrAM, m);

	qsort(arrAB, n, sizeof(ActorBio), cmp);

	for (int i = 0; i < m; i++)
	{
		int right, left;
		right = bSearchMax(arrAB, n, sizeof(ActorBio), &arrAM[i], cmpBSearch);
		left = bSearchMin(arrAB, n, sizeof(ActorBio), &arrAM[i], cmpBSearch);
		if (left != -1)
		{
			if (left == right)
			{
				printf("%s %d %s %s %s\n",
					arrAB[right].name, arrAB[right].birth, arrAB[right].country,
					arrAM[i].name, arrAM[i].movie);
			}
			else
			{
				for (int j = left; j <= right; j++)
				{
					printf("%s %d %s %s %s\n",
						arrAB[j].name, arrAB[j].birth, arrAB[j].country,
						arrAM[i].name, arrAM[i].movie);
				}
			}
		}
	}

	free(arrAB);
	free(arrAM);
	return 0;
}