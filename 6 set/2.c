#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
	char str[8];
	int next;
}node;

static node arr[1000000];
static int arr_ptr = 0;

void print_list(int head)
{
	while (head != -1)
	{
		printf("%s\n", arr[head].str);
		head = arr[head].next;
	}
}

int str_cpy(char* dest, char* str)
{
	for (register int i = 0; i < 8; i++)
	{
		dest[i] = '\0';
	}
	for (register int i = 0; i < strlen(str); i++)
	{
		dest[i] = str[i];
	}
}

void read(char* str, int ind)
{
	char c;
	int i = 0;
	while ((c = getchar()) != EOF && c != '\n')
	{
		str[i++] = c;
	}
	str[i] = '\0';
}

void append(int ind, char* str, int* head)
{
	if (ind == -1)
	{
		arr[arr_ptr].next = *head;
		*head = arr_ptr;
		str_cpy(arr[arr_ptr].str, str);
	}
	else
	{
		arr[arr_ptr].next = arr[ind].next;
		arr[ind].next = arr_ptr;
		str_cpy(arr[arr_ptr].str, str);
	}
	printf("%d\n", arr_ptr++);
}

void delete(int ind, int* head)
{
	if (ind == -1)
	{
		printf("%s\n", arr[*head].str);
		*head = arr[*head].next;
	}
	else
	{
		printf("%s\n", arr[arr[ind].next].str);
		arr[ind].next = arr[arr[ind].next].next;

	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, head, q, tests;
	scanf("%d\n", &tests);

	for (int i = 0; i < tests; i++)
	{
		scanf("%d %d %d\n", &n, &head, &q);
		arr_ptr = 0;
		for (int j = 0; j < n; j++)
		{
			scanf("%s %d", arr[j].str, &arr[j].next);
			arr_ptr++;
		}
		for (int j = 0; j < q; j++)
		{
			int op, ind;
			char str[8];
			scanf("%d", &op);
			switch (op)
			{
			case 0: scanf("%d ", &ind); read(str, ind); append(ind, str, &head); break;
			case 1: scanf("%d\n", &ind); delete(ind, &head); break;
			default: break;
			}
		}
		printf("===\n");
		print_list(head);
		printf("===\n");
	}


}