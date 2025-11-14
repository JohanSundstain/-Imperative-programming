#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char byte;

void print_mtx(short** matrix, int n)
{
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			printf("%d", matrix[i][j]);
		}
		printf("\n");
	}
}

void free_mtx(short** matrix, int n)
{
	for (int i = 0; i < n; i++)
	{
		free(matrix[i]);
	}
	free(matrix);
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n;
	byte c;
	scanf("%d\n", &n);
	short** matrix = (short**)malloc(sizeof(short*) * n);
	for (int i = 0; i < n; i++)
	{
		matrix[i] = (short*)malloc(sizeof(short) * n);
		for (int j = 0; j < n; j++)
		{
			scanf("%c", &c);
			c -= 48;
			matrix[i][j] = c;
		}
		scanf("%c", &c);
	}


	for (int k = 0; k < n; k++)
	{
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < n; j++)
			{
				if (i == j) matrix[i][j] = 1;
				if (matrix[i][j] == 0)
				{
					matrix[i][j] = (matrix[i][k] && matrix[k][j]);
				}
			}
		}
	}


	print_mtx(matrix, n);
	free_mtx(matrix, n);

	return 0;
}