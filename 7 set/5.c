#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int* arr;
int len;



int bin_search(int element)
{
	int left = 0;
	int right = len - 1;
	int middle = (right + left) / 2;
	int min = INT_MAX;
	int index = 0;
	while (left <= right)
	{
		int diff = abs(element - arr[middle]);
		if (diff < min)
		{
			min = diff;
			index = middle;
		}

		if (arr[middle] == element)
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

	return index;
}

int main()
{
	freopen("input.txt", "r", stdin);
	//freopen("output.txt", "w", stdout);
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
	int ind = 0;
	for (int i = 0; i < n; i++)
	{
		scanf("%d\n", &x);
		ind = bin_search(x);
		printf("%d %d\n", ind, abs(arr[ind] - x));
	}

	return 0;
}