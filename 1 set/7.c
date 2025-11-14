#include <stdio.h>

#define abs(x) (x > 0 ? x : -x)

int main()
{
	FILE* f_in = fopen("input.txt", "r");
	FILE* f_out = fopen("output.txt", "w");

	int N, m, p, k, l;

	fscanf(f_in, "%d\n", &N);
	fscanf(f_in, "%d %d %d %d", &m, &p, &k, &l);

	int app_in_floor = m / (p * l - (l - (k - 1)));
	printf("%d\n", app_in_floor);
	int tmp = N % app_in_floor == 0 ? N / app_in_floor : N / app_in_floor + 1;
	int floor, entrance;

	floor = tmp % l == 0 ? l : tmp % l;
	entrance = tmp % l == 0 ? tmp / l : tmp / l + 1;

	fprintf(f_out, "%d %d", entrance, floor);
	fclose(f_in);
	fclose(f_out);
	return 0;
}