#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define abs(x) (x > 0 ? x : -x)

int main()
{
	FILE* f_in = fopen("input.txt", "r");
	FILE* f_out = fopen("output.txt", "w");

	int a, b;
	int arr[4];
	fscanf(f_in, "%d %d", &a, &b);
	if (a <= abs(10000) && b <= abs(10000))
	{
		if (a < 0)
		{
			arr[0] = a % b == 0 ? a / b : a / b - 1;
			arr[1] = a / b;
			arr[2] = a / b;
			arr[3] = a - arr[0] * b;
		}
		else
		{
			arr[0] = a / b;
			arr[1] = a % b == 0 ? a / b : a / b + 1;
			arr[2] = a / b;
			arr[3] = a % b;
		}

		fprintf(f_out, "%d %d %d %d", arr[0], arr[1], arr[2], arr[3]);
	}

	fclose(f_in);
	fclose(f_out);
	return 0;
}