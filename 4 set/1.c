#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void print_time(int h, int m, int s)
{
	printf("%0*d:%0*d:%0*d\n", 2, h, 2, m, 2, s);
}

int main()
{
	FILE* in = fopen("input.txt", "r");
	freopen("output.txt", "w", stdout);
	int n, h, m, s;
	fscanf(in, "%d\n", &n);
	for (int i = 0; i < n; i++)
	{
		fscanf(in, "%d %d %d\n", &h, &m, &s);
		print_time(h, m, s);
	}
	return 0;
}