#include <stdio.h>

static char str[1000000] = { '\0' };

void in_words()
{
	int c;
	int upper = 0, all = 0;
	while ((c = getchar()) != EOF)
	{
		upper = all = 0;

		while ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
		{
			if (c >= 'A' && c <= 'Z') upper++;
			str[all++] = c;
			c = getchar();
		}
		str[all] = '\0';
		if (all != 0) printf("%d/%d %s\n", upper, all, str);
	}
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	in_words();
	printf("\n");
	return 0;
}