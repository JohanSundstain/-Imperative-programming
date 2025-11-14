#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

static int sizeOfHeap = 0;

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

int main()
{
	freopen("input.bin", "rb", stdin);
	freopen("output.bin", "wb", stdout);

	int n;
	fread(&n, sizeof(int), 1, stdin);

	int* heap = (int*)malloc(sizeof(int) * n);
	int* buff = (int*)malloc(sizeof(int) * n);

	fread(buff, sizeof(int), n, stdin);
	fillHeap(heap, buff, n);

	for (int i = 0; i < n; i++)
	{
		//printHeap(heap);
		buff[i] = getMinFromHeap(heap);
		//printf("%d", buff[i]);
	}

	fwrite(buff, sizeof(int), n, stdout);

	free(heap);
	free(buff);
	return 0;
}