#include <stdio.h>

int main()
{
	FILE* f_in;
	FILE* f_out;
	fopen_s(&f_in, "input.txt", "r");
	fopen_s(&f_out, "output.txt", "w");
	int n, sum = 0;
	fscanf_s(f_in, "%d", &n);

	if (n < 1)
	{
		fprintf_s(f_out, "Not correct input!");
	}
	else
	{
		for (int i = 1; i <= n; i++)
		{
			sum += i;
		}

		fprintf_s(f_out, "%d", sum);
	}

	fclose(f_in);
	fclose(f_out);
	return 0;
}

