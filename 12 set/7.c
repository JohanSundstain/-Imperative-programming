#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define infinity INT_MAX

static int sizeOfHeap = 0;

static int* index2heap;
static int* heap2index;

static int ptr;

typedef struct
{
	int inArray;
	int inHeap;
}DataCell;

void siftUp(int*, int);
void siftDown(int*, int);
void addToHeap(int*, int);
void deleteFromHeap(int*, int);

void addToHeap(int* _Heap, int _Key)
{
	_Heap[sizeOfHeap++] = _Key;
	siftUp(_Heap, sizeOfHeap - 1);
}

void swap(int* _Heap, int _IndexFirst, int _IndexSecond)
{
	int tmp = _Heap[_IndexFirst];
	_Heap[_IndexFirst] = _Heap[_IndexSecond];
	_Heap[_IndexSecond] = tmp;

	tmp = heap2index[_IndexFirst];
	heap2index[_IndexFirst] = heap2index[_IndexSecond];
	heap2index[_IndexSecond] = tmp;

	tmp = index2heap[heap2index[_IndexFirst]];
	index2heap[heap2index[_IndexFirst]] = index2heap[heap2index[_IndexSecond]];
	index2heap[heap2index[_IndexSecond]] = tmp;
}

void siftDown(int* _Heap, int idx)
{
	int leftSon = (idx * 2) + 1;
	int rightSon = (idx * 2) + 2;
	int sonIdx = idx;

	if (leftSon < sizeOfHeap && _Heap[leftSon] > _Heap[sonIdx])
	{
		sonIdx = leftSon;
	}

	if (rightSon < sizeOfHeap && _Heap[rightSon] > _Heap[sonIdx])
	{
		sonIdx = rightSon;
	}

	if (sonIdx == idx)
	{

		return;
	}

	swap(_Heap, idx, sonIdx);
	siftDown(_Heap, sonIdx);

	return;
}

void siftUp(int* _Heap, int idx)
{
	int parentIdx = (idx - 1) / 2;
	if (_Heap[idx] > _Heap[parentIdx])
	{
		swap(_Heap, idx, parentIdx);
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

int getMaxFromHeap(int* _Heap)
{
	int max = _Heap[0];
	swap(_Heap, sizeOfHeap - 1, 0);
	sizeOfHeap--;
	siftDown(_Heap, 0);
	return max;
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

void deleteFromHeap(int* _Heap, int _Place)
{
	_Heap[_Place] = infinity;
	siftUp(_Heap, _Place);
	getMaxFromHeap(_Heap);
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n;
	int left = 0;
	int right = 0;
	scanf("%d\n", &n);

	index2heap = (int*)malloc(sizeof(int) * n);
	heap2index = (int*)malloc(sizeof(int) * n);

	int* buff = (int*)malloc(sizeof(int) * n);
	for (int i = 0; i < n; i++)
	{
		scanf("%d", &buff[i]);
	}

	int* heap = (int*)malloc(sizeof(int) * n);

	char c = getchar();
	for (int i = 0; i < 2 * n - 1; i++)
	{
		c = getchar();
		if (c == 'R')
		{
			heap2index[sizeOfHeap] = right;
			index2heap[right] = sizeOfHeap;
			addToHeap(heap, buff[right++]);
			printf("%d\n", heap[0]);
		}
		if (c == 'L')
		{
			int idx = index2heap[left++];
			deleteFromHeap(heap, idx);
			printf("%d\n", heap[0]);
		}
	}

	free(heap);
	free(index2heap);
	free(heap2index);
	free(buff);
	return 0;
}