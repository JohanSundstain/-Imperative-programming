#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct node_S
{
	struct node_S* next;
	int data;
}node;

typedef void (*callback)(void*, int*);

void arrayForeach(void* ctx, callback func, int* array_, int sizeOfArray_)
{
	for (int i = 0; i < sizeOfArray_; i++)
	{
		func(ctx, &array_[i]);
	}
	return;
}

void listForeach(void* ctx, callback func, node* ptrAtList_)
{
	node* currElement = ptrAtList_;
	while (currElement != NULL)
	{
		func(ctx, &currElement->data);
		currElement = currElement->next;
	}
}

void func(void* ctx, int* value)
{
	if (*value % 2 != 0) return;
	else *(int*)ctx += *value;
	return;
}

node* insertToList(node* ptrAtList_, int num)
{
	node* currElement = ptrAtList_;
	node* newElement = (node*)malloc(sizeof(node));
	newElement->next = NULL;
	newElement->data = num;
	if (ptrAtList_ == NULL)
	{
		ptrAtList_ = newElement;
		return ptrAtList_;
	}

	for (; currElement->next != NULL; currElement = currElement->next);
	currElement->next = newElement;
	return ptrAtList_;
}

void freeList(node* ptrAtList_)
{
	node* currElement = ptrAtList_;
	node* tmp = ptrAtList_;
	while (currElement != NULL)
	{
		tmp = currElement;
		currElement = currElement->next;
		free(tmp);
	}
}

void printList(node* ptrAtList_)
{
	node* currElement = ptrAtList_;
	while (currElement != NULL)
	{
		printf("%d ", currElement->data);
		currElement = currElement->next;
	}
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, num;
	node* head = NULL;
	scanf("%d\n", &n);
	int* array = (int*)malloc(sizeof(int) * n);
	for (int i = 0; i < n; i++)
	{
		scanf("%d", &num);
		array[i] = num;
		head = insertToList(head, num);
	}

	int resForArray = 0, resForList = 0;
	//printList(head);

	arrayForeach(&resForArray, func, array, n);
	listForeach(&resForList, func, head);

	printf("%d %d\n", resForArray, resForList);

	free(array);
	freeList(head);
	return 0;
}