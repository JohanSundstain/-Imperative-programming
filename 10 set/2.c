#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#define MAX 1000001

typedef struct {
	char** array;
	int size;
	int idx;
}array;

static array* map;

void fill_arr()
{
	map = (array*)malloc(sizeof(array) * MAX);
	for (int i = 0; i < MAX; i++)
	{
		map[i].array = NULL;
		map[i].size = 0;
		map[i].idx = 0;
	}
}

void str_cpy(char* dest, const char* sour)
{
	int i = 0;
	for (; sour[i] != '\0'; i++)
	{
		dest[i] = sour[i];
	}
	dest[i] = '\0';
}

void write_to_arr(int key, char* value)
{
	if (map[key].size == 0)
	{
		map[key].size = 16;
		map[key].array = (char**)malloc(sizeof(char*) * 16);
		for (int i = 0; i < map[key].size; i++)
		{
			map[key].array[i] = (char*)malloc(sizeof(char) * 8);
		}
	}

	if (map[key].size == map[key].idx)
	{
		map[key].array = (char**)realloc(map[key].array, sizeof(char*) * (map[key].size * 2));
		for (int i = map[key].size; i < map[key].size * 2; i++)
		{
			map[key].array[i] = (char*)malloc(sizeof(char) * 8);
		}
		map[key].size *= 2;
	}

	str_cpy(map[key].array[map[key].idx], value);
	map[key].idx++;
}

void print_arr(int n)
{
	for (int i = 0; i < MAX; i++)
	{
		if (n == 0) break;
		if (map[i].array != NULL)
		{
			for (int j = 0; j < map[i].idx; j++)
			{
				printf("%d %s\n", i, map[i].array[j]);
				n--;
			}
		}
	}
}

void clear_map()
{
	for (int i = 0; i < MAX; i++)
	{
		if (map[i].array != NULL)
		{
			for (int j = 0; j < map[i].idx; j++)
			{
				free(map[i].array[j]);
			}
			free(map[i].array);
		}
	}
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	fill_arr();

	int n;
	scanf("%d\n", &n);


	char buff[8];
	int key;
	for (int i = 0; i < n; i++)
	{
		scanf("%d %s\n", &key, buff);
		write_to_arr(key, buff);
	}

	print_arr(n);
	clear_map();

	return 0;
}