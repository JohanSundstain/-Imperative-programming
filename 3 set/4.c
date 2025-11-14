#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main()
{
    FILE* in = fopen("input.txt", "r");
    FILE* out = fopen("output.txt", "w");
    int max = -10001, n;
    fscanf(in, "%d\n", &n);
    int* arr = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++)
    {
        fscanf(in, "%d ", &arr[i]);
    }

    int sum, ind_s, ind_e;
    for (int i = 0; i < n; i++)
    {
        sum = 0;

        for (int j = i; j < n; j++)
        {
            sum += arr[j];
            if (max < sum)
            {
                max = sum;
                ind_e = j;
                ind_s = i;
            }
        }

    }

    fprintf(out, "%d %d %d\n", ind_s, ind_e, max);
    return 0;
}