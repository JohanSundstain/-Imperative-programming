#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ASCII[256];

void print(int c, int d)
{
	printf("%c ", c);
	for (int i = 0; i < d; i++) printf("#");
	printf("%\n");
}

int main()
{
	freopen("input.txt", "r", stdin);
	//freopen("output.txt", "w", stdout);

	int c;
	while ((c = getchar()) != EOF)
	{
		if (c == '\n') continue;
		ASCII[c]++;
	}

	for (int i = 0; i < 256; i++)
	{
		if (ASCII[i] != 0)
		{
			print(i, ASCII[i]);
		}
	}

	return 0;
}