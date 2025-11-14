#include <stdio.h>

int main()
{
	FILE* f_in = fopen("input.txt", "r");
	FILE* f_out = fopen("output.txt", "w");

	int x, y, z, p = 0;
	fscanf(f_in, "%d %d %d", &x, &y, &z);

	if (x > 0 && y > 0 && z > 0)
	{
		p = 2 * (x * y + y * z + z * x);
		fprintf(f_out, "%d", p);
	}
	else
	{
		int tmp_var;

		if (x <= 0)
		{
			tmp_var = -1;
		}
		else if (y <= 0)
		{
			tmp_var = -2;
		}
		else if (z <= 0)
		{
			tmp_var = -3;
		}
		fprintf(f_out, "%d", tmp_var);
	}
	fclose(f_in);
	fclose(f_out);
	return 0;
}

