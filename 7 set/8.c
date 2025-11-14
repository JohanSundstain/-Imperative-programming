#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define MAX 301000
typedef char bool;
#define true 1
#define false 0

typedef struct Node
{
	double* mem;
	struct Node* next;
}Node;

typedef struct Double_heap
{
	struct Node** list;
	struct Node* curr;
	double* mem_arr;
}Double_heap;

static Node* cache[MAX];

Double_heap* initAllocator(int slotsCount)
{
	Double_heap* heap = (Double_heap*)malloc(sizeof(Double_heap));
	heap->list = (Node**)malloc(sizeof(Node*) * slotsCount);
	heap->mem_arr = (double*)malloc(sizeof(double) * slotsCount);

	heap->list[0] = (Node*)malloc(sizeof(Node));
	heap->list[0]->next = NULL;
	heap->list[0]->mem = &heap->mem_arr[0];

	heap->curr = heap->list[0];

	for (register int i = 1; i < slotsCount; i++)
	{
		heap->list[i] = (Node*)malloc(sizeof(Node));
		heap->list[i - 1]->next = heap->list[i];
		heap->list[i]->mem = &heap->mem_arr[i];
	}
	heap->list[slotsCount - 1]->next = NULL;

	return heap;
}

double* allocDouble(Double_heap* heap)
{
	if (heap->curr == NULL) return NULL;

	Node* tmp = heap->curr;
	heap->curr = heap->curr->next;

	return tmp->mem;
}

void freeDouble(Double_heap* heap, int index)
{
	cache[index]->next = heap->curr;
	heap->curr = cache[index];
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	int size, n, comm, ind;
	scanf("%d %d\n", &size, &n);
	Double_heap* heap = initAllocator(size);
	double* ptr;
	double tmp;
	for (int i = 0; i < n; i++)
	{
		scanf("%d ", &comm);
		if (comm == 0)
		{
			cache[i] = heap->curr;
			ptr = allocDouble(heap);
			printf("%p\n", ptr);
			if (ptr) scanf("%lf\n", ptr);
			else scanf("%lf\n", &tmp);
		}
		if (comm == 1)
		{
			scanf("%d\n", &ind);
			freeDouble(heap, ind);
		}
		if (comm == 2)
		{
			scanf("%d\n", &ind);
			printf("%0.5lf\n", *cache[ind]->mem);
		}
	}

	return 0;
}