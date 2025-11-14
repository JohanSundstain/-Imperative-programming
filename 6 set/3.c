#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int ASCII;

static int ptr = 0;
ASCII** cache;

inline write(char* str)
{
	register char c;
	register unsigned i = 0;
	while ((c = getchar()) != EOF && c != '\n')
	{
		cache[ptr][c]++;
		str[i++] = c;
	}
	str[i] = '\0';
}

inline char* create_str(char* str, int len)
{
	str = (char*)malloc(sizeof(char) * (len + 1));
	write(str);
	return str;
}

int main()
{

	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n, comm, len, ind;
	char c;
	scanf("%d\n", &n);

	cache = (ASCII**)malloc(sizeof(ASCII*) * n);
	for (int i = 0; i < n; i++)
	{
		cache[i] = (ASCII*)calloc(256, sizeof(ASCII));
	}

	char* arr[100000] = { NULL };

	for (int i = 0; i < n; i++)
	{
		scanf("%d ", &comm);
		//———————————NO SWITCHES ? ———————————
		//⠀⣞⢽⢪⢣⢣⢣⢫⡺⡵⣝⡮⣗⢷⢽⢽⢽⣮⡷⡽⣜⣜⢮⢺⣜⢷⢽⢝⡽⣝
		//⠸⡸⠜⠕⠕⠁⢁⢇⢏⢽⢺⣪⡳⡝⣎⣏⢯⢞⡿⣟⣷⣳⢯⡷⣽⢽⢯⣳⣫⠇
		//⠀⠀⢀⢀⢄⢬⢪⡪⡎⣆⡈⠚⠜⠕⠇⠗⠝⢕⢯⢫⣞⣯⣿⣻⡽⣏⢗⣗⠏⠀
		//⠀⠪⡪⡪⣪⢪⢺⢸⢢⢓⢆⢤⢀⠀⠀⠀⠀⠈⢊⢞⡾⣿⡯⣏⢮⠷⠁⠀⠀
		//⠀⠀⠀⠈⠊⠆⡃⠕⢕⢇⢇⢇⢇⢇⢏⢎⢎⢆⢄⠀⢑⣽⣿⢝⠲⠉⠀⠀⠀⠀
		//⠀⠀⠀⠀⠀⡿⠂⠠⠀⡇⢇⠕⢈⣀⠀⠁⠡⠣⡣⡫⣂⣿⠯⢪⠰⠂⠀⠀⠀⠀
		//⠀⠀⠀⠀⡦⡙⡂⢀⢤⢣⠣⡈⣾⡃⠠⠄⠀⡄⢱⣌⣶⢏⢊⠂⠀⠀⠀⠀⠀⠀
		//⠀⠀⠀⠀⢝⡲⣜⡮⡏⢎⢌⢂⠙⠢⠐⢀⢘⢵⣽⣿⡿⠁⠁⠀⠀⠀⠀⠀⠀⠀
		//⠀⠀⠀⠀⠨⣺⡺⡕⡕⡱⡑⡆⡕⡅⡕⡜⡼⢽⡻⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		//⠀⠀⠀⠀⣼⣳⣫⣾⣵⣗⡵⡱⡡⢣⢑⢕⢜⢕⡝⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		//⠀⠀⠀⣴⣿⣾⣿⣿⣿⡿⡽⡑⢌⠪⡢⡣⣣⡟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		//⠀⠀⠀⡟⡾⣿⢿⢿⢵⣽⣾⣼⣘⢸⢸⣞⡟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		//⠀⠀⠀⠀⠁⠇⠡⠩⡫⢿⣝⡻⡮⣒⢽⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		//—————————————————————————————
		if (comm == 0)
		{
			scanf("%d ", &len);
			arr[ptr++] = create_str(arr[ptr], len);
		}
		if (comm == 1)
		{
			scanf("%d ", &ind);
			free(&arr[ind][0]);
		}
		if (comm == 2)
		{
			scanf("%d\n", &ind);
			printf("%s\n", arr[ind]);
		}
		if (comm == 3)
		{
			scanf("%d %c\n", &ind, &c);
			printf("%d\n", cache[ind][c]);
		}
	}

	for (int i = 0; i < n; i++)
	{
		if (!arr[i]) free(arr[i]);
	}
}