#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef long long int int64_t;

int main()
{
	FILE* in = fopen("input.txt", "rb");
	FILE* out = fopen("output.txt", "wb");

	int arr[2];

	fread(arr, sizeof(int), 2, in);
	int64_t half_sum = (int64_t)arr[0] + (int64_t)arr[1];
	int64_t res;
	if (abs(half_sum) % 2 == 0)
	{
		res = half_sum / 2;
	}
	else
	{
		res = (half_sum - 1) / 2;
	}
	fwrite(&res, sizeof(int), 1, out);

	fclose(in);
	fclose(out);
}