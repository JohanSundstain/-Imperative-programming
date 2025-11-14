#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char byte;

typedef struct
{
	int* buffer;
	int begin, end;
	int size, count;
}queue;

static queue right;
static queue left;

byte get_byte(char c)
{
	if (c >= '0' && c <= '9')
	{
		return (c - '0');
	}

	if (c >= 'A' && c <= 'Z')
	{
		return (c - 'A') + 10;
	}
}

void fill_buffs(int n)
{
	right.buffer = (int*)calloc(((n * 2) + 1), sizeof(int));
	left.buffer = (int*)calloc(((n * 2) + 1), sizeof(int));
	right.begin = left.begin = 0;
	right.size = left.size = (n * 2) + 1;
	for (int i = 0; i < n; i++)
	{
		right.buffer[i] = -(i + 1);
		left.buffer[i] = (i + 1);
	}
	right.count = left.count = n;
	right.end = n - 1;
	left.end = n - 1;
}

int get_back(int from)
{
	int tmp;
	if (from == 1)
	{
		if (right.count == 0)
		{
			return right.size + 1;
		}
		right.count--;
		if (right.end == 0)
		{
			right.end = right.size - 1;
			tmp = right.buffer[0];
			right.buffer[0] = 0;
			return tmp;
		}
		tmp = right.buffer[right.end];
		right.buffer[right.end--] = 0;
		return tmp;
	}
	else
	{
		if (left.count == 0)
		{
			return left.size + 1;
		}
		left.count--;
		if (left.end == 0)
		{
			tmp = left.buffer[0];
			left.buffer[0] = 0;
			left.end = left.size - 1;
			return tmp;
		}
		tmp = left.buffer[left.end];
		left.buffer[left.end--] = 0;
		return tmp;
	}
}

int get_front(int from)
{
	int tmp;
	if (from == 1)
	{
		if (right.count == 0)
		{
			return right.size + 1;
		}
		right.count--;
		if (right.begin == right.size - 1)
		{
			tmp = right.buffer[right.size - 1];
			right.buffer[right.size - 1] = 0;
			right.begin = 0;
			return tmp;
		}
		tmp = right.buffer[right.begin];
		right.buffer[right.begin++] = 0;
		return tmp;
	}
	else
	{
		if (left.count == 0)
		{
			return left.size + 1;
		}
		left.count--;
		if (left.begin == left.size - 1)
		{
			tmp = left.buffer[left.size - 1];
			left.buffer[left.size - 1] = 0;
			left.begin = 0;
			return tmp;
		}
		tmp = left.buffer[left.begin];
		left.buffer[left.begin++] = 0;
		return tmp;
	}
}

int insert_front(int card, int to)
{
	if (to == 1)
	{
		right.count++;
		if (right.begin == 0)
		{
			right.begin = right.size - 1;
			right.buffer[right.begin] = card;
			return;
		}
		right.buffer[--right.begin] = card;
	}
	else
	{
		left.count++;
		if (left.begin == 0)
		{
			left.begin = left.size - 1;
			left.buffer[left.begin] = card;
			return;
		}
		left.buffer[--left.begin] = card;
	}
	return;
}

int insert_back(int card, int to)
{
	if (to == 1)
	{
		right.count++;
		if (right.end == right.size - 1)
		{
			right.end = 0;
			right.buffer[right.end] = card;
			return;
		}
		right.buffer[++right.end] = card;
	}
	else
	{
		left.count++;
		if (left.end == left.size - 1)
		{
			left.end = 0;
			left.buffer[left.end] = card;
			return;
		}
		left.buffer[++left.end] = card;
	}
	return;
}

void exec(byte comm)
{
	if (comm == 15 || comm == 10 || comm == 0 || comm == 5)
	{
		return;
	}
	byte mask = 8;
	int from, where, to;
	int card;

	if ((mask & comm) == mask)
	{
		from = 1; // right 
	}
	else
	{
		from = 0; // left
	}

	mask = 4;
	if ((mask & comm) == mask)
	{
		card = get_back(from);
	}
	else
	{
		card = get_front(from);
	}

	if (card == right.size + 1) return;

	mask = 2;
	if ((mask & comm) == mask)
	{
		to = 1; // right
	}
	else
	{
		to = 0; // left
	}

	mask = 1;
	if ((mask & comm) == mask)
	{
		insert_back(card, to);
	}
	else
	{
		insert_front(card, to);
	}

}

void print_queue()
{
	printf("%d ", left.count);
	if (left.count != 0)
	{
		for (left.begin; left.begin != left.end; left.begin++)
		{
			printf("%d ", left.buffer[left.begin]);
			if (left.begin == left.size - 1)
			{
				left.begin = -1;
			}

		}
		printf("%d ", left.buffer[left.begin]);
	}

	printf("\n");
	printf("%d ", right.count);
	if (right.count != 0)
	{
		for (right.begin; right.begin != right.end; right.begin++)
		{
			printf("%d ", right.buffer[right.begin]);
			if (right.begin == right.size - 1)
			{
				right.begin = -1;
			}
		}
		printf("%d ", right.buffer[right.begin]);
	}
}

void print()
{
	printf("\n");
	printf("%d %d\n", right.begin, right.end);
	for (int i = 0; i < right.size; i++)
	{
		printf("%d ", right.buffer[i]);
	}
	printf("\n");
	printf("%d %d\n", left.begin, left.end);
	for (int i = 0; i < right.size; i++)
	{
		printf("%d ", left.buffer[i]);
	}
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, m;
	scanf("%d %d\n", &n, &m);
	fill_buffs(n);
	byte res;
	char c;
	for (int i = 0; i < m; i++)
	{
		scanf("%c", &c);
		res = get_byte(c);
		exec(res);
		//print();

	}

	//print();
	//printf("\n");
	print_queue();

	return 0;
}