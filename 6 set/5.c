#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000010

struct Node
{
	char data[8];
	int key;
	struct Node* next;
};

static struct Node* list[MAX] = { NULL };
static struct Node* cache[MAX] = { NULL };

char str_len(const char*);

void str_cpy(char* dest, const char* str)
{
	register int i = 0;
	int n = str_len(str);
	for (i = 0; i < n; i++)
	{
		dest[i] = str[i];
	}
	dest[i] = '\0';
}

char str_len(const char* str)
{
	register char c = 0;
	while (*str != EOF && *str++ != '\0')
	{
		c++;
	}
	return c;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int k;
	scanf("%d\n", &k);
	char buff[8];
	int key;

	register struct Node* curr;
	for (int i = 0; i < k; i++)
	{
		scanf("%d %s\n", &key, buff);

		if (list[key] == NULL)
		{
			list[key] = (struct Node*)malloc(sizeof(struct Node));
			list[key]->key = key;
			str_cpy(list[key]->data, buff);
			list[key]->next = NULL;
			cache[key] = list[key];
		}
		else
		{
			cache[key]->next = (struct Node*)malloc(sizeof(struct Node));
			cache[key] = cache[key]->next;
			str_cpy(cache[key]->data, buff);
			cache[key]->key = key;
			cache[key]->next = NULL;
		}
	}

	register int i = 0;
	for (; i < MAX; i++)
	{
		while (list[i] != NULL)
		{
			printf("%d %s\n", list[i]->key, list[i]->data);
			list[i] = list[i]->next;
			k--;
		}
		if (k == 0) break;
	}
}