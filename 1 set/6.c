#include <stdio.h>

#define abs(x) (x > 0 ? x : -x)

int main()
{
	FILE* f_in = fopen("input.txt", "r");
	FILE* f_out = fopen("output.txt", "w");

	int n, position_min, position_max, min = 10001, max = -10001;
	fscanf(f_in, "%d\n", &n);
	if (n >= 1 && n <= 20)
	{
		int current_num;
		for (int i = 0; i < n; i++)
		{
			fscanf(f_in, "%d ", &current_num);
			if (current_num > max)
			{
				max = current_num;
				position_max = i + 1;
			}
			if (current_num < min)
			{
				min = current_num;
				position_min = i + 1;
			}
		}

		fprintf(f_out, "%d %d %d %d", min, position_min, max, position_max);
	}

	fclose(f_in);
	fclose(f_out);
	return 0;
}