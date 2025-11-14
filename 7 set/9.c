#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define VALTYPE int

typedef struct Node_s
{
	struct Node_s* xorlinks;
	VALTYPE value;
} Node;

typedef struct List_s
{
	Node* first;
	Node* last;
	int length;
} List;

static Node* cache[1000000];
static cache_ptr = 0;
static List* list;
static int left_p, right_p;

Node*xor (Node* ptr_prev, Node* ptr_next)
{
	return (Node*)((size_t)ptr_next ^ (size_t)ptr_prev);
}

void init_list()
{
	list = (List*)malloc(sizeof(List));
	list->length = 0;
	list->first = NULL;
	list->last = NULL;
}

Node* add_between(Node* left, Node* right, VALTYPE val)
{
	Node* new_node = (Node*)malloc(sizeof(Node));
	new_node->value = val;
	list->length++;

	if (left == NULL && right == NULL)
	{
		new_node->xorlinks = NULL;
		list->first = new_node;
		list->last = new_node;
		return new_node;
	}

	if (left == list->first && left_p == -1)
	{
		new_node->xorlinks = xor (NULL, list->first);
		list->first->xorlinks = xor (new_node, list->first->xorlinks);
		list->first = new_node;
		return new_node;
	}

	if (right == list->last && right_p == -1)
	{
		new_node->xorlinks = xor (NULL, list->last);
		list->last->xorlinks = xor (list->last->xorlinks, new_node);
		list->last = new_node;
		return new_node;
	}

	new_node->xorlinks = xor (left, right);
	left->xorlinks = xor (xor (left->xorlinks, right), new_node);
	right->xorlinks = xor (xor (right->xorlinks, left), new_node);

	return new_node;
}

void print_and_free()
{
	Node* curr = list->first;
	Node* prev = NULL;
	Node* next;

	while (curr != NULL)
	{
		printf("%d\n", curr->value);
		next = xor (prev, curr->xorlinks);
		prev = curr;
		curr = next;
	}

	for (int i = 0; i < cache_ptr; i++)
	{
		if (cache[i] != NULL)
		{
			free(cache[i]);
			cache[i] = NULL;
		}
	}
	free(list);
	cache_ptr = 0;
}

int find_by_data(VALTYPE data)
{
	for (int i = 0; i < cache_ptr; i++)
	{
		if (cache[i] == NULL) continue;
		if (cache[i]->value == data)
		{
			return i;
		}
	}
}

VALTYPE erase_left(Node* left, Node* right)
{
	VALTYPE data;
	list->length--;
	if (list->length == 0)
	{
		data = list->first->value;
		int index = find_by_data(data);
		free(cache[index]);
		cache[index] = NULL;
		list->first = NULL;
		list->last = NULL;
		return data;
	}
	if (right_p == -1)
	{
		Node* prev = list->last->xorlinks;
		prev->xorlinks = xor (list->last, prev->xorlinks);
		data = list->last->value;
		list->last = prev;
		int index = find_by_data(data);
		free(cache[index]);
		cache[index] = NULL;
		return data;
	}
	else
	{
		Node* prev = xor (right, left->xorlinks);
		if (prev == NULL)
		{
			list->length++;
			left_p = -1;
			erase_right(list->first, right);
			return;
		}
		prev->xorlinks = xor (right, xor (prev->xorlinks, left));
		right->xorlinks = xor (xor (right->xorlinks, left), prev);
		data = left->value;
		free(left);
		cache[left_p] = NULL;
		return data;
	}
}

VALTYPE erase_right(Node* left, Node* right)
{
	VALTYPE data;
	list->length--;
	if (list->length == 0)
	{
		data = list->first->value;
		int index = find_by_data(data);
		free(cache[index]);
		cache[index] = NULL;
		list->first = NULL;
		list->last = NULL;
		return data;
	}
	if (left_p == -1)
	{
		Node* next = list->first->xorlinks;
		next->xorlinks = xor (list->first, next->xorlinks);
		data = list->first->value;
		list->first = next;
		for (int i = 0; i < cache_ptr; i++)
		{
			if (cache[i] == NULL) continue;
			if (cache[i]->value == data)
			{
				free(cache[i]);
				cache[i] = NULL;
				break;
			}
		}
		return data;
	}
	else
	{
		Node* next = xor (left, right->xorlinks);
		if (next == NULL)
		{
			list->length++;
			right_p = -1;
			erase_left(left, list->last);
			return;
		}
		next->xorlinks = xor (xor (next->xorlinks, right), left);
		left->xorlinks = xor (xor (left->xorlinks, right), next);
		data = right->value;
		free(right);
		cache[right_p] = NULL;
		return data;
	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, test, comm;
	int data;

	scanf("%d\n", &n);
	for (int i = 0; i < n; i++)
	{
		scanf("%d\n", &test);
		init_list();
		for (int j = 0; j < test; j++)
		{
			scanf("%d ", &comm);

			//———————————NO SWITCHES ? ———————————
			//⠀⣞⢽⢪⢣⢣⢣⢫⡺⡵⣝⡮⣗⢷⢽⢽⢽⣮⡷⡽⣜⣜⢮⢺⣜⢷⢽⢝⡽⣝
			//⠸⡸⠜⠕⠕⠁⢁⢇⢏⢽⢺⣪⡳⡝⣎⣏⢯⢞⡿⣟⣷⣳⢯⡷⣽⢽⢯⣳⣫⠇
			//⠀⠀⢀⢀⢄⢬⢪⡪⡎⣆⡈⠚⠜⠕⠇⠗⠝⢕⢯⢫⣞⣯⣿⣻⡽⣏⢗⣗⠏⠀
			//⠀⠪⡪⡪⣪⢪⢺⢸⢢⢓⢆⢤⢀⠀⠀⠀⠀⠈⢊⢞⡾⣿⡯⣏⢮⠷⠁⠀⠀
			//⠀⠀⠀⠈⠊⠆⡃⠕⢕⢇⢇⢇⢇⢇⢏⢎⢎⢆⢄⠀⢑⣽⣿⢝⠲⠉⠀⠀⠀⠀
			//⠀⠀⠀⠀⠀⡿⠂⠠⠀⡇⢇⠕⢈⣀⠀⠁⠡⠣⡣⡫⣂⣿⠯⢪⠰⠂⠀⠀⠀⠀
			//⠀⠀⠀⠀⡦⡙⡂⢀⢤⢣⠣⡈⣾⡃⠠⠄⠀⡄⢱⣌⣶⢏⢊⠂⠀⠀⠀⠀⠀⠀
			//⠀⠀⠀⠀⢝⡲⣜⡮⡏⢎⢌⢂⠙⠢⠐⢀⢘⢵⣽⣿⡿⠁⠁⠀⠀⠀⠀⠀⠀⠀
			//⠀⠀⠀⠀⠨⣺⡺⡕⡕⡱⡑⡆⡕⡅⡕⡜⡼⢽⡻⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
			//⠀⠀⠀⠀⣼⣳⣫⣾⣵⣗⡵⡱⡡⢣⢑⢕⢜⢕⡝⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
			//⠀⠀⠀⣴⣿⣾⣿⣿⣿⡿⡽⡑⢌⠪⡢⡣⣣⡟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
			//⠀⠀⠀⡟⡾⣿⢿⢿⢵⣽⣾⣼⣘⢸⢸⣞⡟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
			//⠀⠀⠀⠀⠁⠇⠡⠩⡫⢿⣝⡻⡮⣒⢽⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
			//—————————————————————————————

			if (comm == 0)
			{
				scanf("%d %d %d\n", &left_p, &right_p, &data);
				if (left_p == -1 && right_p == -1)
				{
					cache[cache_ptr++] = add_between(list->first, list->last, data);
				}
				else if (left_p == -1)
				{
					cache[cache_ptr++] = add_between(list->first, cache[right_p], data);
				}
				else if (right_p == -1)
				{
					cache[cache_ptr++] = add_between(cache[left_p], list->last, data);
				}
				else
				{
					cache[cache_ptr++] = add_between(cache[left_p], cache[right_p], data);
				}
			}
			else if (comm == 1)
			{
				scanf("%d %d\n", &left_p, &right_p);
				if (left_p == -1)
				{
					erase_right(list->first, cache[right_p]);
				}
				else
				{
					erase_right(cache[left_p], cache[right_p]);
				}
			}
			else
			{
				scanf("%d %d\n", &left_p, &right_p);
				if (right_p == -1)
				{
					erase_left(cache[left_p], list->last);
				}
				else
				{
					erase_left(cache[left_p], cache[right_p]);
				}
			}
		}
		print_and_free();
		printf("===\n");
	}
	return 0;
}