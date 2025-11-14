#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef char bool;
#define true 1
#define false 0

#define MAX 1000010
// [0] Token, [1] - token->strs
bool isFree[2] = { false, false };

typedef struct
{
	char** strs;
	int num;
}Tokens;

static int cache[MAX + 1 / 2];

int str_len(const char*);

inline bool is_separator(char c, const char* str)
{
	return c == str[0] || c == str[1] || c == str[2] || c == str[3] || c == EOF || c == '\0';
}

int str_len(const char* str)
{
	register int n = 0;
	while (*str != EOF && *str++ != '\0')
	{
		n++;
	}
	return n;
}

int number_of_words(const char* delims, char* str)
{
	register char c;
	int ptr = 0, count;
	int n = 0, i = 0;
	bool in_word;
	while ((c = getchar()) != EOF && c != '\n')
	{
		in_word = false;
		count = 0;
		str[i++] = c;
		while (!is_separator(c, delims))
		{
			c = getchar();
			str[i++] = c;
			count++;
			in_word = true;
		}

		if (in_word)
		{
			cache[ptr++] = count;
			n++;
		}
	}

	str[i] = '\0';

	return n;
}

void tokensSplit(Tokens* tokens, const char* str, const char* delims)
{
	if (isFree[1])
	{
		printf("%d\n", tokens->num);
		char c;
		int ind = 0, word_ptr, ptr = 0;
		int len = str_len(str);
		for (int i = 0; i < len; i++)
		{
			word_ptr = 0;
			if (!is_separator(str[i], delims))
			{
				tokens->strs[ptr] = (char*)malloc(sizeof(char) * (cache[ptr] + 1));
				while (!is_separator(str[i], delims))
				{
					tokens->strs[ptr][word_ptr++] = str[i++];
				}
				tokens->strs[ptr][word_ptr] = '\0';
				printf("%s\n", tokens->strs[ptr]);
				ptr++;
			}
		}
	}
	else
	{
		printf("%d\n", tokens->num);
	}
}

void tokensFree(Tokens* tokens)
{
	if (!isFree[0])
	{
		for (int i = 0; i < tokens->num; i++)
		{
			if (tokens->strs[i]) free(tokens->strs[i]);
		}
		if (isFree[1])
		{
			free(tokens->strs);
		}
		free(tokens);
		isFree[0] = true;
	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	const char* separators = ".:;,";
	char str[MAX + 1];
	int n = number_of_words(separators, str);
	Tokens* token = (Tokens*)malloc(sizeof(Tokens));

	if (n != 0)
	{
		token->strs = (char**)malloc(sizeof(char*) * n);
		isFree[1] = true;
	}

	token->num = n;

	tokensSplit(token, str, separators);
	tokensFree(token);
	printf("");
	return 0;
}