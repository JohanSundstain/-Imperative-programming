#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
	double num;
	int next;
}node;

static node arr[100000];

void print_list(int head)
{
	while (head != -1)
	{
		printf("%0.3lf\n", arr[head].num);
		head = arr[head].next;
	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, f, ind;
	double data;
	scanf("%d %d\n", &n, &f);

	for (int i = 0; i < n; i++)
	{
		scanf("%lf %d\n", &data, &ind);
		arr[i].num = data;
		arr[i].next = ind;
	}

	print_list(f);
}