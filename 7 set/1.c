#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void str_cpy(char* dest, char* str)
{
	register int i = 0;
	for (; i < strlen(str); i++)
	{
		dest[i] = str[i];
	}
	dest[i] = '\0';
}

void print_list(int* arr, char** strs, int n)
{
	register int i = 0;
	for (; i < n; i++)
	{
		printf("%d %s\n", arr[i], strs[i]);
	}
}

void free_arr(int* arr, char** strs, int n)
{
	free(arr);
	for (int i = 0; i < n; i++)
	{
		free(strs[i]);
	}
	free(strs);
}

void shake_sort(unsigned* arr, char** strs, int n)
{
	int right = 0, left = n - 1;
	while (right <= left)
	{
		for (int i = right; i < left; i++)
		{
			if (arr[i] > arr[i + 1])
			{
				arr[i] = arr[i + 1] + arr[i];
				arr[i + 1] = arr[i] - arr[i + 1];
				arr[i] = arr[i] - arr[i + 1];

				char* ptr = strs[i];
				strs[i] = strs[i + 1];
				strs[i + 1] = ptr;
			}
		}
		left--;

		for (int i = left; i > right; i--)
		{
			if (arr[i] < arr[i - 1])
			{
				arr[i] = arr[i - 1] + arr[i];
				arr[i - 1] = arr[i] - arr[i - 1];
				arr[i] = arr[i] - arr[i - 1];

				char* ptr = strs[i];
				strs[i] = strs[i - 1];
				strs[i - 1] = ptr;
			}
		}
		right++;
	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);


	int k;
	scanf("%d\n", &k);
	int* key_arr = (int*)malloc(sizeof(int) * k);
	char** str = (char**)malloc(sizeof(char*) * k);
	for (int i = 0; i < k; i++)
	{
		str[i] = (char*)malloc(sizeof(char) * 8);
	}
	char buff[8];
	int key;
	for (int i = 0; i < k; i++)
	{
		scanf("%d %s\n", &key, buff);
		str_cpy(str[i], buff);
		key_arr[i] = key;
	}


	shake_sort(key_arr, str, k);

	print_list(key_arr, str, k);

	free_arr(key_arr, str, k);
}