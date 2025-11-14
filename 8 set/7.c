#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char byte;

typedef struct Node_s {
	struct Node_s* next;
	struct Node_s* prev;
	double value;
} Node;

static Node* head;
static Node* tail;

static Node* arr[100001];
static int ptr_at_free = 0;
static int count_of_el = 0;

Node* get_address(double* ptr)
{
	return ((byte*)ptr - offsetof(struct Node_s, value));
}

double* initList()
{
	tail = NULL;
	head = NULL;
	return NULL;
}

void freeList(double* head)
{
	Node* curr = get_address(head);
	Node* tmp;
	while (curr != NULL)
	{
		tmp = curr;
		curr = curr->next;
		free(tmp);
	}
	return;
}

double* getNext(double* curr)
{
	Node* ptr = get_address(curr);
	ptr = ptr->next;
	return &ptr->value;
}

double* getPrev(double* curr)
{
	Node* ptr = get_address(curr);
	ptr = ptr->prev;
	return &ptr->value;
}

double* addAfter(double* where, double newval, int index)
{
	Node* ptr = get_address(where);
	Node* n_node = (Node*)malloc(sizeof(Node));
	n_node->next = NULL;
	n_node->prev = NULL;
	n_node->value = newval;
	arr[ptr_at_free++] = n_node;

	if (index == -1)
	{
		if (count_of_el >= 1)
		{
			n_node->next = head;
			head->prev = n_node;
			head = n_node;
		}
		else
		{
			head = n_node;
			tail = n_node;
		}
	}
	else
	{
		if (count_of_el == 1)
		{
			n_node->prev = tail;
			tail->next = n_node;
			tail = n_node;
		}
		else
		{
			if (ptr == tail)
			{
				n_node->prev = tail;
				tail->next = n_node;
				tail = n_node;
			}
			else
			{
				n_node->next = ptr->next;
				n_node->prev = ptr;
				ptr->next->prev = n_node;
				ptr->next = n_node;
			}
		}



	}

	count_of_el++;
	return &n_node->value;
}

double* addBefore(double* where, double newval, int index)
{
	Node* ptr = get_address(where);
	Node* n_node = (Node*)malloc(sizeof(Node));
	n_node->next = NULL;
	n_node->prev = NULL;
	n_node->value = newval;
	arr[ptr_at_free++] = n_node;

	if (index == -1)
	{
		if (count_of_el >= 1)
		{
			n_node->prev = tail;
			tail->next = n_node;
			tail = n_node;
		}
		else
		{
			head = n_node;
			tail = n_node;
		}
	}
	else
	{
		if (count_of_el == 1)
		{
			n_node->next = head;
			head->prev = n_node;
			head = n_node;

		}
		else
		{
			if (ptr == head)
			{
				n_node->next = head;
				head->prev = n_node;
				head = n_node;
			}
			else
			{
				n_node->prev = ptr->prev;
				n_node->next = ptr;
				ptr->prev->next = n_node;
				ptr->prev = n_node;
			}
		}
	}

	count_of_el++;
	return &n_node->value;
}

void print_list()
{
	Node* curr = head;
	while (curr != NULL)
	{
		printf("%0.3lf\n", curr->value);
		curr = curr->next;
	}
}

void erase(double* what)
{
	Node* ptr = get_address(what);
	double data = ptr->value;

	if (count_of_el == 1)
	{
		free(head);
		initList();
		count_of_el--;
		printf("%0.3lf\n", data);

		return;
	}

	if (ptr == head)
	{
		head = head->next;
		head->prev = NULL;
		free(ptr);
	}
	else if (ptr == tail)
	{
		tail = tail->prev;
		tail->next = NULL;
		free(ptr);
	}
	else
	{
		ptr->next->prev = ptr->prev;
		ptr->prev->next = ptr->next;
		free(ptr);
	}

	count_of_el--;
	printf("%0.3lf\n", data);

	return;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	initList();

	int n, comm, index, tests;
	double data;

	scanf("%d\n", &tests);
	for (int i = 0; i < tests; i++)
	{
		ptr_at_free = 0;
		count_of_el = 0;
		scanf("%d\n", &n);
		for (int j = 0; j < n; j++)
		{
			scanf("%d ", &comm);
			if (comm == 1)
			{
				scanf("%d %lf\n", &index, &data);
				if (index == -1) addAfter(&head->value, data, index);
				else addAfter(&arr[index]->value, data, index);
			}
			if (comm == -1)
			{
				scanf("%d %lf\n", &index, &data);
				if (index == -1) addBefore(&head->value, data, index);
				else addBefore(&arr[index]->value, data, index);
			}
			if (comm == 0)
			{
				scanf("%d\n", &index);
				erase(&arr[index]->value);
			}
		}
		printf("===\n");
		print_list();
		printf("===\n");
		freeList(&head->value);
		initList();
	}

}
