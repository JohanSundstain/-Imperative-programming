#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (strcmp(arrAB[i].name, arrAM[j].name) == 0)
			{
				printf("%s %d %s %s %s\n",
					arrAB[i].name, arrAB[i].birth, arrAB[i].country, arrAM[j].name, arrAM[j].movie);
			}
		}
	}

	return 0;
}