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

int cmpAB(const void* _ObjFirts, const void* _ObjSecond)
{
	const ActorBio* firstObj = (ActorBio*)_ObjFirts;
	const ActorBio* secondObj = (ActorBio*)_ObjSecond;

	return strcmp(firstObj->name, secondObj->name);
}

int32_t cmpAM(const void* _ObjFirst, const void* _ObjSecond)
{
	const ActorMovie* firstObj = (ActorMovie*)_ObjFirst;
	const ActorMovie* secondObj = (ActorMovie*)_ObjSecond;
	return strcmp(firstObj->name, secondObj->name);
}

void mergeArrays(ActorBio* _ArrayFirst, size_t _SizeOfArrF,
	ActorMovie* _ArraySecond, size_t _SizeOfArrS)
{
	size_t idxF = 0;
	size_t idxS = 0;
	while (1)
	{
		if (idxF == _SizeOfArrF) break;
		if (idxS == _SizeOfArrS) break;

		if (strcmp(_ArrayFirst[idxF].name, _ArraySecond[idxS].name) == 0)
		{
			size_t begFa = idxF;
			size_t endFa = idxF;
			size_t begSa;
			size_t endSa;
			while (strcmp(_ArrayFirst[begFa].name, _ArrayFirst[endFa].name) == 0
				&& endFa < _SizeOfArrF)
			{
				begSa = idxS;
				endSa = idxS;
				while (strcmp(_ArraySecond[begSa].name, _ArraySecond[endSa].name) == 0
					&& endSa < _ArraySecond)
				{
					printf("%s %d %s %s %s\n",
						_ArrayFirst[endFa].name, _ArrayFirst[endFa].birth, _ArrayFirst[endFa].country,
						_ArraySecond[endSa].name, _ArraySecond[endSa].movie);
					endSa++;
				}
				endFa++;
			}
			idxF = endFa;
			idxS = endSa;
			continue;
		}
		else
		{
			if (strcmp(_ArrayFirst[idxF].name, _ArraySecond[idxS].name) < 0)
			{
				idxF++;
			}
			else
			{
				idxS++;
			}
		}
	}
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

	qsort(arrAB, n, sizeof(ActorBio), cmpAB);
	qsort(arrAM, m, sizeof(ActorMovie), cmpAM);

	mergeArrays(arrAB, n, arrAM, m);

	free(arrAB);
	free(arrAM);
	return 0;
}