#include <stdio.h>
#include <stdlib.h>

int main()
{
	FILE* f_in;
	FILE* f_out;
	fopen_s(&f_in, "input.txt", "r");
	fopen_s(&f_out, "output.txt", "w");
	int n, sum = 0;
	fscanf_s(f_in, "%d\n", &n);
	if (n >= 1 && n <= 100)
	{
		int current_num;
		for (int i = 0; i < n; i++)
		{
			fscanf_s(f_in, "%d ", &current_num);
			sum += current_num % 2 == 0 ? current_num : 0;
		}
		fprintf_s(f_out, "%d", sum);
	}
	else
	{
		fprintf_s(f_out, "Not correct input!");
	}

	fclose(f_in);
	fclose(f_out);
	return 0;
}