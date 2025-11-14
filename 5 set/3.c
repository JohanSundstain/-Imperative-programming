#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
	char name[16];
	int age;
}Label;

typedef struct
{
	int cntTotal;
	int cntLong;
} NameStats;

typedef struct
{
	int cntTotal;
	int cntAdults;
	int cntKids;
} AgeStats;

short str_len(const char* str)
{
	short len = 0;
	while (*str++ != '\0')
	{
		len++;
	}
	return len;
}

void calcStats(const Label* arr, int cnt, NameStats* oNames, AgeStats* oAges)
{
	for (int i = 0; i < cnt; i++)
	{
		if (arr[i].age < 14)
		{
			oAges->cntKids++;
		}
		else if (arr[i].age >= 18)
		{
			oAges->cntAdults++;
		}

		if (str_len(arr[i].name) > 10)
		{
			oNames->cntLong++;
		}
	}
	oAges->cntTotal = oNames->cntTotal = cnt;
	printf("names: total = %d\nnames: long = %d\nages: total = %d\nages: adult = %d\nages: kid = %d\n",
		oAges->cntTotal, oNames->cntLong, oAges->cntTotal, oAges->cntAdults, oAges->cntKids);
}

int main()
{

	Label arr[1000];
	NameStats name_stat = { 0,0 };
	AgeStats age_stat = { 0,0,0 };

	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	int n;
	scanf("%d\n", &n);

	for (int i = 0; i < n; i++)
	{
		char buff[4];
		scanf("%s %d %s\n", arr[i].name, &arr[i].age, buff);
	}

	calcStats(arr, n, &name_stat, &age_stat);

	return 0;
}