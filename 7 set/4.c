#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int* arr;
int len;

int bin_search(int element)
{
	int left = 0;
	int right = len - 1;
	int middle = (right + left) / 2;
	while (left <= right)
	{
		if (arr[middle] == element && arr[middle] != arr[middle + 1])
		{
			return middle;
		}
		else if (arr[middle] > element)
		{
			right = middle - 1;
		}
		else
		{
			left = middle + 1;
		}
		middle = (right + left) / 2;
	}
	return -1;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	int n;
	scanf("%d\n", &n);
	len = n;
	arr = (int*)malloc(sizeof(int) * n);
	for (int i = 0; i < n; i++)
	{
		scanf("%d\n", &arr[i]);
	}

	scanf("%d\n", &n);
	int x;
	int prev = 0;
	for (int i = 0; i < n; i++)
	{
		scanf("%d\n", &x);
		prev = bin_search(prev + x);
		printf("%d\n", prev);
	}

	return 0;
}