#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define MAX 1001


static int video_data[2][MAX];
int max_id = -1, max_rep = -1, max_sec = -1;

int get_length_num(int n)
{
	int c = 0;
	while (n > 0)
	{
		c++;
		n /= 10;
	}
	return c;
}

int find_max()
{
	for (int i = 0; i < MAX; i++)
	{
		if (video_data[0][i] != 0)
		{
			if (i > max_id) max_id = i;
			if (video_data[0][i] > max_rep) max_rep = video_data[0][i];
			if (video_data[1][i] > max_sec) max_sec = video_data[1][i];
		}
	}

	max_id = get_length_num(max_id) + 1;
	max_rep = get_length_num(max_rep) + 1;
	max_sec = get_length_num(max_sec) + 1;

}

void print()
{
	printf("+");
	for (int i = 0; i < max_id + 1; i++)
	{
		printf("-");
	}
	printf("+");
	for (int i = 0; i < max_rep + 1; i++)
	{
		printf("-");
	}
	printf("+");
	for (int i = 0; i < max_sec + 1; i++)
	{
		printf("-");
	}
	printf("+\n");
}

void print_table(int n)
{
	find_max();

	for (int i = 0; i < MAX; i++)
	{
		if (video_data[0][i] != 0)
		{
			print();
			printf("|% *d |% *d |% *d |\n",
				max_id, i, max_rep, video_data[0][i], max_sec, video_data[1][i]);
		}
	}
	print();
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, id, sec;
	scanf("%d\n", &n);
	for (int i = 0; i < n; i++)
	{
		scanf("%d %d\n", &id, &sec);
		video_data[0][id]++;
		video_data[1][id] += sec;
	}

	print_table(n);

	return 0;
}