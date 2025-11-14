#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

void swap(ActorBio* _Array, size_t _IndexF, size_t _IndexS)
{
	ActorBio tmp = _Array[_IndexF];
	_Array[_IndexF] = _Array[_IndexS];
	_Array[_IndexS] = tmp;
}

typedef struct TreeNode_s
{
	ActorBio* arrValues;
	int idx, size;
	struct TreeNode_s* left, * right;
}TNode;

TNode* appendToTree(TNode* _Root, ActorBio* _Key)
{
	if (_Root == NULL)
	{
		_Root = (TNode*)malloc(sizeof(TNode));
		_Root->left = NULL;
		_Root->right = NULL;
		_Root->size = 2;
		_Root->idx = 1;
		_Root->arrValues = (ActorBio*)malloc(sizeof(ActorBio) * _Root->size);
		memcpy(&_Root->arrValues[0], _Key, sizeof(ActorBio));
		return _Root;
	}

	TNode* curr = _Root;
	TNode* prev = NULL;
	while (curr != NULL)
	{
		prev = curr;
		if (strcmp(_Key->name, curr->arrValues[0].name) > 0)
		{
			curr = curr->right;
		}
		else if (strcmp(_Key->name, curr->arrValues[0].name) < 0)
		{
			curr = curr->left;
		}
		else
		{
			if (curr->idx == curr->size)
			{
				curr->size *= 2;
				curr->arrValues = (ActorBio*)realloc(curr->arrValues, sizeof(ActorBio) * curr->size);
			}
			memcpy(&curr->arrValues[curr->idx++], _Key, sizeof(ActorBio));
			return _Root;
		}
	}

	TNode* nNode = (TNode*)malloc(sizeof(TNode));
	nNode->idx = 1;
	nNode->size = 2;
	nNode->arrValues = (ActorBio*)malloc(sizeof(ActorBio) * nNode->size);
	memcpy(&nNode->arrValues[0], _Key, sizeof(ActorBio));
	nNode->left = NULL;
	nNode->right = NULL;

	if (strcmp(_Key->name, prev->arrValues[0].name) > 0)
	{
		prev->right = nNode;
	}
	else
	{
		prev->left = nNode;
	}
	return _Root;
}


void printTree(TNode* _Node)
{
	if (_Node == NULL) return;
	printTree(_Node->left);
	for (int i = 0; i < _Node->idx; i++)
	{
		printf("%s\n", _Node->arrValues[i].name);
	}
	printTree(_Node->right);
}

TNode* findNode(TNode* _Root, char* _Key)
{
	if (_Root == NULL) return NULL;
	TNode* curr = _Root;

	while (curr != NULL)
	{
		if (strcmp(_Key, curr->arrValues[0].name) > 0)
		{
			curr = curr->right;
		}
		else if (strcmp(_Key, curr->arrValues[0].name) < 0)
		{
			curr = curr->left;
		}
		else
		{
			return curr;
		}
	}

	return NULL;
}

void freeTree(TNode* _Root)
{
	if (_Root == NULL) return;
	TNode* left = _Root->left;
	TNode* right = _Root->right;
	free(_Root);
	freeTree(left);
	freeTree(right);
}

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
	//freopen("output.txt", "w", stdout);
	srand(time(NULL));

	TNode* root = NULL;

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
		swap(arrAB, i, rand() % n);
	}

	for (int i = 0; i < n; i++)
	{
		root = appendToTree(root, &arrAB[i]);
	}

	for (int i = 0; i < m; i++)
	{
		TNode* foundNode = findNode(root, arrAM[i].name);
		if (foundNode != NULL)
		{
			for (int j = 0; j < foundNode->idx; j++)
			{
				printf("%s %d %s %s %s\n",
					foundNode->arrValues[j].name, foundNode->arrValues[j].birth, foundNode->arrValues[j].country,
					arrAM[i].name, arrAM[i].movie);
			}
		}
	}

	freeTree(root);
	free(arrAB);
	free(arrAM);
	return 0;
}