#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

void reverse(char* start, int len)
{
	for (int i = 0, j = len - 1; i < len / 2 && j >= len / 2; i++, j--)
	{

		char c = start[i];
		start[i] = start[j];
		start[j] = c;
	}
	printf("%s\n", start);
}

int main()
{
	FILE* in = fopen("input.txt", "r");
	freopen("output.txt", "w", stdout);
	int n;
	char buff[256] = { '\0' };
	fscanf(in, "%d\n", &n);
	for (int i = 0; i < n; i++)
	{
		fscanf(in, "%s", buff);
		reverse(buff, strlen(buff));
	}
	return 0;
}