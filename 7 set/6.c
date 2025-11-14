#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct node_s
{
	struct node_s* next;
	int num;
}Node;

Node* main_node;

void init_list(int n)
{
	Node* curr = (Node*)malloc(sizeof(Node));
	main_node = (Node*)malloc(sizeof(Node));
	main_node->num = 1;
	main_node->next = curr;
	for (int i = 2; i <= n; i++)
	{
		curr->num = i;
		if (i == n)
		{
			curr->next = main_node;
		}
		else
		{
			curr->next = (Node*)malloc(sizeof(Node));
			curr = curr->next;
		}

	}
}

Node* delete_node(Node* curr, Node* prev)
{
	if (curr == main_node)
	{
		main_node = curr->next;
	}
	prev->next = curr->next;
	free(curr);
	return prev->next;
}


int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	int n, step;
	scanf("%d %d\n", &n, &step);
	init_list(n);

	int count_delete = n - 1;

	Node* curr = main_node, * prev = curr;
	for (int i = 1; count_delete != 0; i++)
	{
		if (i % step == 0 && i != 0)
		{
			printf("%d\n", curr->num);
			curr = delete_node(curr, prev);
			count_delete--;
		}
		else
		{
			prev = curr;
			curr = curr->next;
		}

	}
	printf("%d\n", main_node->num);
	free(main_node);

	return 0;
}