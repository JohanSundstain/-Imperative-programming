#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

static int alphabet[26];

int shift(int start, int end, int count)
{
	int t = alphabet[start];
	alphabet[start] = alphabet[end];
	alphabet[end] = t;

	sort(start + 1, count);

	return 1;
}

int sort(int start, int end)
{
	for (int i = start + 1; i < end; i++) {
		int tmp = alphabet[i];
		int j = i;
		while ((j > start) && (alphabet[j - 1] > tmp)) {
			alphabet[j] = alphabet[j - 1];
			j--;
		}
		alphabet[j] = tmp;
	}
}

int main()
{
	FILE* in = fopen("input.txt", "r");
	FILE* out = fopen("output.txt", "w");

	int n;
	char c;

	fscanf(in, "%d\n", &n);

	for (int i = 0; i < n; i++)
	{
		fscanf(in, "%c", &c);
		getc(in);
		alphabet[i] = (int)c;
	}

	int min = 256, start = 0, end = 0;

	for (int i = n - 1; i > 0; i--)
	{
		if (alphabet[i - 1] < alphabet[i])
		{
			start = i - 1;
			break;
		}
	}

	int el = alphabet[start];

	for (int i = start + 1; i < n; i++)
	{
		if (alphabet[i] < min && alphabet[i] > el)
		{
			min = alphabet[i];
			end = i;
		}
	}

	shift(start, end, n);

	for (int i = 0; i < n; i++)
	{
		fprintf(out, "%c", alphabet[i]);
		if (i != n - 1) fprintf(out, " ");
	}

	return 0;
}