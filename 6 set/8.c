#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned char bool;
#define true 1
#define false 0

double sqrt_(double x)
{
	double eps = 0.0001;
	double S = x, a = 1, b = x;
	while (fabs(a - b) > eps)
	{
		a = (a + b) / 2;
		b = S / a;
	}
	return (a + b) / 2;
}

typedef struct Node_s
{
	struct Node_s* next_b;
	struct Node_s* next;
	int data;
	int after;
	bool is_big;

}Node;

struct
{
	struct Node_s* head;
}main_node;

static int length = 0;
static int favorable = 0;
static int all_nodes = 0;

bool calc_probability()
{
	int probability = rand() % length;
	if (probability < favorable)
	{
		return true;
	}

	return false;
}

Node* create_node(int data, bool is_big)
{
	Node* n_node = (Node*)malloc(sizeof(Node));
	n_node->data = data;
	n_node->after = 0;
	n_node->is_big = is_big;
	n_node->next = NULL;
	n_node->next_b = NULL;
	return n_node;

}

void insert(int index, int num)
{
	index--;
	int i = 0;
	Node* curr = main_node.head;
	Node* n_node = create_node(num, false);

	if (index == -1)
	{
		n_node->next = main_node.head;
		main_node.head = n_node;
		return;
	}

	if (!curr->is_big)
	{
		i = 0;
		while (i < index && curr->is_big != true)
		{
			i++;
			curr = curr->next;
		}

		if (curr->is_big != true)
		{
			n_node->next = curr->next;
			curr->next = n_node;
			return;
		}
	}

	index -= i;

	while (curr->after < index)
	{
		index -= curr->after;
		curr = curr->next_b;
	}

	if (curr->next_b != NULL && curr->after == index)
	{
		curr = curr->next_b;
		index = 0;
	}

	curr->after++;
	for (i = 0; i < index; i++)
	{
		curr = curr->next;
	}
	n_node->next = curr->next;
	curr->next = n_node;

	return;
}

void insert_b(int index, int num)
{
	index--;
	int i = 0;
	Node* curr = main_node.head;
	Node* n_node = create_node(num, true);

	if (index == -1)
	{
		n_node->next = main_node.head;
		main_node.head = n_node;

		curr = main_node.head->next;

		i = 1;
		while (curr != NULL && curr->is_big != true)
		{
			i++;
			curr = curr->next;
		}
		if (curr == NULL) i--;

		n_node->after = i;

		if (curr != NULL && curr->is_big == true)
		{
			n_node->next_b = curr;
		}

		return;
	}

	if (!curr->is_big)
	{
		i = 0;
		while (i < index && curr->is_big != true)
		{
			i++;
			curr = curr->next;
		}

		if (curr->is_big != true)
		{
			n_node->next = curr->next;
			curr->next = n_node;

			curr = n_node->next;

			i = 1;
			while (curr != NULL && curr->is_big != true)
			{
				i++;
				curr = curr->next;
			}

			if (curr == NULL) i--;
			n_node->after = i;

			if (curr != NULL && curr->is_big == true)
			{
				n_node->next_b = curr;
			}
			return;
		}
	}

	index -= i;
	Node* prev;
	while (curr->after < index)
	{
		index -= curr->after;
		curr = curr->next_b;
	}

	if (curr->next_b != NULL && curr->after == index)
	{
		curr = curr->next_b;
		index = 0;
	}

	prev = curr;

	curr->next_b = n_node; 
	for (i = 0; i < index; i++)
	{
		curr = curr->next;
	}
	prev->after = i + 1;

	n_node->next = curr->next;
	curr->next = n_node;


	curr = n_node->next;
	i = 1;
	while (curr != NULL && curr->is_big != true)
	{
		i++;
		curr = curr->next;
	}
	if (curr == NULL) i--;
	n_node->after = i;

	if (curr != NULL && curr->is_big == true)
	{
		n_node->next_b = curr;
	}

	return;
}

void insert_at(int index, int num)
{

	if (all_nodes == 0)
	{
		all_nodes++;
		main_node.head = create_node(num, true);
		main_node.head->is_big = calc_probability();
		return;
	}

	all_nodes++;
	if (calc_probability())
	{
		insert_b(index, num);
	}
	else
	{
		insert(index, num);
	}

	return;
}

int get_at(int index)
{
	if (index == 0)
	{
		return  main_node.head->data;
	}

	Node* curr = main_node.head;
	int i = 0;
	if (!curr->is_big)
	{
		while (i < index && curr->is_big == false)
		{
			i++;
			curr = curr->next;
		}

		if (curr->is_big != true)
		{
			return curr->data;
		}
	}

	index -= i;
	while (curr->after < index)
	{
		index -= curr->after;
		curr = curr->next_b;
	}

	for (i = 0; i < index; i++)
	{
		curr = curr->next;
	}

	return curr->data;
}

void free_list()
{
	Node* curr = main_node.head;
	Node* tmp = curr;
	while (curr->next != NULL)
	{
		curr = curr->next;
		free(tmp);
		tmp = curr;
	}
	free(tmp);
}

int main()
{
	srand(time(0));
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int index = 0, num = 0, comm = 0;

	scanf("%d\n", &length);
	favorable = (int)sqrt_(length);

	for (int i = 0; i < length; i++)
	{
		scanf("%d ", &comm);
		switch (comm)
		{
		case 0: scanf("%d %d\n", &index, &num); insert_at(index, num); break;
		case 1: scanf("%d\n", &index); printf("%d\n", get_at(index)); break;
		default: break;
		}
	}

	printf("\n");
	free_list();
	return 0;
}