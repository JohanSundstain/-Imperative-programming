#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct TreeNode_s
{
	int value;
	int copies;
	struct TreeNode_s* left, * right;
}TNode;

static int* array;
static int idx;

void swap(int* _ValFirst, int* _ValSecond)
{
	int tmp = *_ValFirst;
	*_ValFirst = *_ValSecond;
	*_ValSecond = tmp;
}

TNode* appendToTree(TNode* _Root, int _Key)
{
	if (_Root == NULL)
	{
		_Root = (TNode*)malloc(sizeof(TNode));
		_Root->left = NULL;
		_Root->right = NULL;
		_Root->value = _Key;
		_Root->copies = 1;
		return _Root;
	}

	TNode* curr = _Root;
	TNode* prev = NULL;
	while (curr != NULL)
	{
		prev = curr;
		if (_Key > curr->value)
		{
			curr = curr->right;
		}
		else if (_Key < curr->value)
		{
			curr = curr->left;
		}
		else
		{
			curr->copies++;
			return _Root;
		}
	}

	TNode* nNode = (TNode*)malloc(sizeof(TNode));
	nNode->copies = 1;
	nNode->value = _Key;
	nNode->left = NULL;
	nNode->right = NULL;

	if (_Key > prev->value)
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
	for (int i = 0; i < _Node->copies; i++)
	{
		array[idx++] = _Node->value;
	}
	printTree(_Node->right);
}

int main()
{
	freopen("input.bin", "rb", stdin);
	freopen("output.bin", "wb", stdout);
	srand(time(NULL));

	TNode* root = NULL;
	int n;
	fread(&n, sizeof(int), 1, stdin);
	int* buff = (int*)malloc(sizeof(int) * n);
	array = (int*)malloc(sizeof(int) * n);
	fread(buff, sizeof(int), n, stdin);

	for (int i = 0; i < n; i++)
	{
		int randIdx = rand() % n;
		swap(&buff[i], &buff[randIdx]);
	}

	for (int i = 0; i < n; i++)
	{
		root = appendToTree(root, buff[i]);
	}

	printTree(root);
	fwrite(array, sizeof(int), n, stdout);
	free(array);
	free(buff);
	return 0;
}