#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int ptr_list = 0;
typedef struct Node
{
	struct Node* next;
	struct Node* prev;
	void* data;
	int index;
}Node;

typedef struct List
{
	struct Node* head;
	struct Node* tail;
	int len;
}List;

List* list;

void initList()
{
	list = (List*)malloc(sizeof(List));
	list->tail = NULL;
	list->head = NULL;
	list->len = 0;
}

Node* addAfter(Node* node, void* ptr, int ind)
{
	Node* new_node = (Node*)malloc(sizeof(Node));
	new_node->data = ptr;
	new_node->index = ptr_list++;
	new_node->next = NULL;
	new_node->prev = NULL;
	if (list->len == 0)
	{
		list->head = new_node;
		list->tail = new_node;
		list->len++;
		new_node->next = NULL;
		new_node->prev = NULL;
		return new_node;
	}
	list->len++;
	if (ind == -1)
	{
		new_node->next = node;
		new_node->prev = NULL;
		node->prev = new_node;
		list->head = new_node;
	}
	else if (node == list->tail)
	{
		new_node->prev = node;
		new_node->next = NULL;
		node->next = new_node;
		list->tail = new_node;
	}
	else
	{
		new_node->next = node->next;
		new_node->prev = node;
		node->next->prev = new_node;
		node->next = new_node;
	}

	return new_node;
}

Node* addBefore(Node* node, void* ptr, int ind)
{
	Node* new_node = (Node*)malloc(sizeof(Node));
	new_node->data = ptr;
	new_node->index = ptr_list++;

	if (list->len == 0)
	{
		list->head = new_node;
		list->tail = new_node;
		list->len++;
		new_node->next = NULL;
		new_node->prev = NULL;
		return new_node;
	}
	list->len++;
	if (ind == -1)
	{
		new_node->prev = node;
		new_node->next = NULL;
		node->next = new_node;
		list->tail = new_node;
	}
	else if (node == list->head)
	{
		new_node->next = node;
		new_node->prev = NULL;
		node->prev = new_node;
		list->head = new_node;
	}
	else
	{
		new_node->next = node;
		new_node->prev = node->prev;
		node->prev->next = new_node;
		node->prev = new_node;
	}

	return new_node;
}

Node* get_at(int index, int comm)
{
	if (list->len > 0)
	{

		Node* curr;
		if (index == -1)
		{
			return comm == 1 ? list->head : list->tail;
		}

		curr = list->head;
		while (curr->index != index) curr = curr->next;
		return curr;
	}
	return  comm == 1 ? list->head : list->tail;
}

void* erase(Node* node, int ind)
{
	void* data = NULL;
	if (list->len == 0) return;
	if (list->len == 1)
	{
		data = list->head->data;
		free(list->head->data);
		free(list->head);
		list->head = NULL;
		list->tail = NULL;
	}
	else
	{
		Node* tmp;
		if (node == list->head)
		{
			data = node->data;
			free(node->data);
			list->head = list->head->next;
			list->head->prev = NULL;
			free(node);
		}
		else if (node == list->tail)
		{
			data = node->data;
			free(node->data);
			list->tail = list->tail->prev;
			list->tail->next = NULL;
			free(node);
		}
		else
		{
			node->prev->next = node->next;
			node->next->prev = node->prev;
			free(node->data);
			free(node);
		}
	}
	list->len--;
	return data;
}

void free_list()
{
	if (list == NULL) return;
	Node* curr = list->head;
	Node* tmp;
	while (curr != NULL)
	{
		tmp = curr;
		curr = curr->next;
		free(tmp->data);
		free(tmp);
	}
	free(list);
}

void print_list()
{
	Node* curr = list->head;
	while (curr != NULL)
	{
		printf("%d\n", *((int*)(curr->data)));
		curr = curr->next;
	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int tests;
	int number_of, first, last, oprs;
	int index = 0, num = 0, comm = 0;


	scanf("%d\n", &tests);

	for (int i = 0; i < tests; i++)
	{
		scanf("%d\n", &oprs);

		ptr_list = 0;
		initList();
		Node* curr = (Node*)malloc(sizeof(Node));
		curr->next = NULL;
		curr->prev = NULL;

		for (int j = 0; j < oprs; j++)
		{
			scanf("%d %d", &comm, &index);

			if (comm == 1)
			{
				void* data = (int*)malloc(sizeof(int));
				scanf(" %d\n", (int*)data);
				curr = get_at(index, comm);
				addAfter(curr, data, index);
			}
			if (comm == -1)
			{
				void* data = (int*)malloc(sizeof(int));
				scanf(" %d\n", (int*)data);
				curr = get_at(index, comm);
				addBefore(curr, data, index);
			}
			if (comm == 0)
			{
				curr = get_at(index, comm);
				erase(curr, index);
			}
		}
		print_list();
		printf("===\n");
		free_list();
	}

	return 0;
}