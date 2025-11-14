#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>
#define MAX 5001

typedef struct
{
	int in[MAX];
	int cin, cout;
}node;

static node graph[MAX];
static int sen_nodes[MAX];
static bool flags[MAX];

void insert_in_graph(int idx, int el)
{
	graph[idx].in[graph[idx].cin++] = el;
	graph[el].cout++;
}

int get_min(int* arr, int n)
{
	int min = INT_MAX;
	int idx = 0;

	for (int i = 0; i < n; i++)
	{
		if (min > arr[i] && flags[i] == false)
		{
			min = arr[i];
			idx = i;
		}
	}

	flags[idx] = true;
	return min;

}

void init_graph(int n, int m)
{
	for (int i = 0; i < n; i++)
	{
		graph[i].cin = 0;

	}
}

int cmp_gt(const void* _firtstArg, const void* _secondArg)
{
	return  *(int*)_firtstArg - *(int*)_secondArg;
}

int cmp_lt(const void* _firtstArg, const void* _secondArg)
{
	return *(int*)_secondArg - *(int*)_firtstArg;
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, m;
	int sorted[MAX];
	int sortedIdx = 0;

	scanf("%d %d\n", &n, &m);
	init_graph(n, m);

	int a, b;
	for (int i = 0; i < m; i++)
	{
		scanf("%d %d\n", &a, &b);
		insert_in_graph(a - 1, b - 1);
	}

	int c = 0;
	for (int i = 0; i < n; i++)
	{
		if (graph[i].cout == 0)
		{
			sen_nodes[c++] = i;
		}
	}

	int start = 0;

	while (c > start)
	{
		int idx = get_min(sen_nodes, c);
		start++;

		sorted[sortedIdx++] = idx;

		for (int i = 0; i < graph[idx].cin; i++)
		{
			graph[graph[idx].in[i]].cout--;

			if (graph[graph[idx].in[i]].cout == 0)
			{
				sen_nodes[c++] = graph[idx].in[i];
			}
		}
	}

	for (int i = 0; i < n; i++)
	{
		if (graph[i].cout > 0)
		{
			printf("bad course\n");
			return 0;
		}
	}

	for (int i = 0; i < sortedIdx; i++)
	{
		printf("%d ", sorted[i] + 1);
	}

	return 0;
}