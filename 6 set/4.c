#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
	int data;
	int prev;
	int next;
}node;

typedef struct
{
	int head;
	int tail;
}connect_node;

static int ptr = 0;
static node list[200000];
static connect_node main_node;

void print_list()
{
	int curr = main_node.head;
	while (curr != -1)
	{
		printf("%d\n", list[curr].data);
		curr = list[curr].next;
	}
}

void add_back(int, int);
void add_front(int, int);

void add_back(int ind, int num)
{
	list[ptr].data = num;

	if (ind == main_node.head)
	{
		add_front(-1, num);
		return;
	}
	else if (ind == -1)
	{
		list[ptr].prev = main_node.tail;
		list[ptr].next = -1;
		list[main_node.tail].next = ptr;
		main_node.tail = ptr;
	}
	else
	{
		list[ptr].prev = list[ind].prev;
		list[ptr].next = ind;
		list[list[ind].prev].next = ptr;
		list[ind].prev = ptr;
	}
	printf("%d\n", ptr++);
}

void add_front(int ind, int num)
{
	list[ptr].data = num;

	if (ind == main_node.tail)
	{
		add_back(-1, num);
		return;
	}
	if (ind == -1)
	{
		list[ptr].next = main_node.head;
		list[ptr].prev = -1;
		list[main_node.head].prev = ptr;
		main_node.head = ptr;
	}
	else
	{
		list[ptr].next = list[ind].next;
		list[ptr].prev = ind;
		list[list[ind].next].prev = ptr;
		list[ind].next = ptr;
	}
	printf("%d\n", ptr++);
}

void delete(int ind)
{
	int num = list[ind].data;

	if (ind == main_node.head)
	{
		list[list[main_node.head].next].prev = -1;
		if (main_node.head == main_node.tail) main_node.tail = ptr;
		main_node.head = list[main_node.head].next;
	}
	else if (ind == main_node.tail)
	{
		list[list[main_node.tail].prev].next = -1;
		if (main_node.tail == main_node.head) main_node.head = ptr;
		main_node.tail = list[main_node.tail].prev;
	}
	else
	{
		list[list[ind].prev].next = list[ind].next;
		list[list[ind].next].prev = list[ind].prev;
	}

	printf("%d\n", num);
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
		ptr = 0;

		scanf("%d %d %d %d\n", &number_of, &first, &last, &oprs);

		main_node.head = first;
		main_node.tail = last;

		for (int j = 0; j < number_of; j++)
		{
			scanf("%d %d %d\n", &list[ptr].data, &list[ptr].next, &list[ptr].prev);
			ptr++;
		}
		for (int j = 0; j < oprs; j++)
		{
			scanf("%d ", &comm);
			switch (comm)
			{
			case 1: scanf("%d %d\n", &index, &num); add_front(index, num); break;
			case -1: scanf("%d %d\n", &index, &num); add_back(index, num); break;
			case 0:  scanf("%d\n", &index); delete(index); break;

			default:break;
			}
		}
		printf("===\n");
		print_list();
		printf("===\n");
	}
}