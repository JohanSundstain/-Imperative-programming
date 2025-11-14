#include <stdio.h>

struct Time
{
	int hours;
	int minuts;
	int seconds;
};


int main()
{
	struct Time time;

	FILE* f_in = fopen("input.txt", "r");
	FILE* f_out = fopen("output.txt", "w");

	int n;

	fscanf(f_in, "%d %d %d %d", &time.hours, &time.minuts, &time.seconds, &n);

	int minuts, hours, seconds;
	seconds = n + time.seconds;
	time.seconds = seconds % 60;

	minuts = (seconds / 60) + time.minuts;
	time.minuts = minuts % 60;

	hours = minuts / 60 + time.hours;
	time.hours = hours % 24;

	fprintf(f_out, "%d %d %d", time.hours, time.minuts, time.seconds);

	fclose(f_in);
	fclose(f_out);
	return 0;
}