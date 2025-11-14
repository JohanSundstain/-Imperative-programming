#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

typedef struct
{
	int* in;
	int cin, cout;
	int size;
}node;

static node* graph;
static int sizeOfHeap = 0;
static int sorted[100001];
static int heap[200001];

void siftUp(int*, int);
void siftDown(int*, int);
void addToHeap(int*, int);

void addToHeap(int* _Heap, int _Key)
{
	_Heap[sizeOfHeap++] = _Key;
	siftUp(_Heap, sizeOfHeap - 1);
}

void swap(int* _ValueFirst, int* _ValueSecond)
{
	int tmp = *_ValueFirst;
	*_ValueFirst = *_ValueSecond;
	*_ValueSecond = tmp;
}

void siftDown(int* _Heap, int idx)
{
	int leftSon = (idx * 2) + 1;
	int rightSon = (idx * 2) + 2;
	int sonIdx = idx;

	if (leftSon < sizeOfHeap && _Heap[leftSon] < _Heap[sonIdx])
	{
		sonIdx = leftSon;
	}

	if (rightSon < sizeOfHeap && _Heap[rightSon] < _Heap[sonIdx])
	{
		sonIdx = rightSon;
	}

	if (sonIdx == idx)
	{
		return;
	}

	swap(&_Heap[idx], &_Heap[sonIdx]);
	siftDown(_Heap, sonIdx);

	return;
}

void siftUp(int* _Heap, int idx)
{
	int parentIdx = (idx - 1) / 2;
	if (_Heap[idx] < _Heap[parentIdx])
	{
		swap(&_Heap[idx], &_Heap[parentIdx]);
		siftUp(_Heap, parentIdx);
	}
	return;
}

void fillHeap(int* _Heap, int* _Buff, int _SizeOfBuffer)
{
	for (int i = 0; i < _SizeOfBuffer; i++)
	{
		addToHeap(_Heap, _Buff[i]);
	}
}

int getMinFromHeap(int* _Heap)
{
	int min = _Heap[0];
	swap(&_Heap[0], &_Heap[sizeOfHeap - 1]);
	sizeOfHeap--;
	siftDown(_Heap, 0);
	return min;
}

void printHeap(int* _Heap)
{
	printf("\n");
	for (int i = 0; i < sizeOfHeap; i++)
	{
		printf("%d ", _Heap[i]);
	}
	printf("\n");
}

void insertInGraph(int idx, int el)
{
	if (graph[idx].in == NULL)
	{
		graph[idx].size = 1;
		graph[idx].in = (int*)malloc(sizeof(int));
		graph[idx].in[graph[idx].cin++] = el;
		graph[el].cout++;
		return;
	}
	if (graph[idx].size == graph[idx].cin)
	{
		graph[idx].size *= 2;
		graph[idx].in = (int*)realloc(graph[idx].in, sizeof(int) * graph[idx].size);
	}
	graph[idx].in[graph[idx].cin++] = el;
	graph[el].cout++;
}

void initGraph(int n, int m)
{
	for (int i = 0; i < n; i++)
	{
		graph[i].in = NULL;
		graph[i].size = 0;
		graph[i].cin = 0;
		graph[i].cout = 0;
	}
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, m;
	scanf("%d %d\n", &n, &m);

	int sortedIdx = 0;
	graph = (node*)malloc(sizeof(node) * n);

	initGraph(n, m);

	int a, b;
	for (int i = 0; i < m; i++)
	{
		scanf("%d %d\n", &a, &b);
		insertInGraph(a - 1, b - 1);
	}

	int c = 0;
	for (int i = 0; i < n; i++)
	{
		if (graph[i].cout == 0)
		{
			addToHeap(heap, i);
		}
	}

	while (sizeOfHeap > 0)
	{
		int idx = getMinFromHeap(heap);

		sorted[sortedIdx++] = idx;

		for (int i = 0; i < graph[idx].cin; i++)
		{
			graph[graph[idx].in[i]].cout--;

			if (graph[graph[idx].in[i]].cout == 0)
			{
				addToHeap(heap, graph[idx].in[i]);
			}
		}
	}

	for (int i = 0; i < n; i++)
	{
		if (graph[i].cout > 0)
		{
			printf("bad course\n");
			return 0;
		}
	}

	for (int i = 0; i < sortedIdx; i++)
	{
		printf("%d ", sorted[i] + 1);
	}


	for (int i = 0; i < n; i++)
	{
		free(graph[i].in);
	}
	free(graph);

	return 0;
}