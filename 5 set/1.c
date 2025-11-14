#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct DateTime_s {
	int year, month, day;
	int hours, minutes, seconds;
};

int main()
{
	FILE* in = fopen("input.txt", "r");
	//freopen("output.txt", "w", stdout);
	int n, ind = 0;
	double tmp_days;
	double tmp_seconds;
	double min = 100000000.0;
	fscanf(in, "%d\n", &n);

	struct DateTime_s* DateTime = (struct DateTime_s*)malloc(sizeof(struct DateTime_s) * n);
	for (int i = 0; i < n; i++)
	{
		fscanf(in, "%d %d %d %d %d %d\n",
			&DateTime[i].year, &DateTime[i].month, &DateTime[i].day,
			&DateTime[i].hours, &DateTime[i].minutes, &DateTime[i].seconds
		);

		tmp_seconds = ((DateTime[i].hours) + (DateTime[i].minutes / 60.0) + (DateTime[i].seconds / 3600.0)) / 24.0;

		tmp_days = ((DateTime[i].year * 365) + (DateTime[i].month * 30) + DateTime[i].day) + tmp_seconds;

		if (tmp_days < min)
		{
			min = tmp_days;
			ind = i;
		}
	}

	printf("%d %d %d %d %d %d\n",
		DateTime[ind].year, DateTime[ind].month, DateTime[ind].day,
		DateTime[ind].hours, DateTime[ind].minutes, DateTime[ind].seconds);
}