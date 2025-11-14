#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

static int months[12] = { 31, 28, 31,30,31,30,31,31, 30, 31, 30,31 };
static int day, month, year;

void check_years()
{
	if ((year % 4 != 0) || (year % 100 == 0) && (year % 400 != 0))
	{
		months[1] = 28;
	}
	else
	{
		months[1] = 29;
	}
}

void check_month()
{
	if (month > 12)
	{
		month = 1;
		year++;
	}
}

void check_days(int* add_days)
{
	if ((*add_days) <= 31)
	{
		if ((*add_days) <= months[month - 1])
		{
			day = (*add_days);
		}
		else
		{
			day = (*add_days) - months[month - 1];
			month++;
		}
		(*add_days) = 0;
	}
}

int main()
{

	FILE* in = fopen("input.txt", "r");
	FILE* out = fopen("output.txt", "r");

	int added_days;

	fscanf(in, "%d %d %d %d", &day, &month, &year, &added_days);

	check_years();
	if (day + added_days <= months[month - 1])
	{
		day = day + added_days;
		added_days = 0;
	}
	else
	{
		added_days -= months[month - 1] - day;
		month++;
		day = 1;
		check_month();
		check_days(&added_days);
	}


	while (added_days > 0)
	{
		check_years(year);
		added_days -= months[month - 1];
		month++;
		check_month();
		check_days(&added_days);

	}

	printf("%d %d %d\n", day, month, year);

	return 0;
}