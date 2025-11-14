#include <stdio.h>
#include <stdlib.h>

int main()
{
    FILE* out = fopen("output.txt", "w");
    FILE* in = fopen("input.txt", "r");

    int n;
    fscanf(in, "%d\n", &n);

    int* a = (int*)malloc(sizeof(int) * n);
    int* b = (int*)malloc(sizeof(int) * n);

    for (int i = 0; i < n; i++)
    {
        fscanf(in, "%d ", &a[i]);
        b[i] = 0;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            if (a[i] > a[j]) b[i]++;
        }
        fprintf(out, "%d ", b[i]);
    }

    return 0;
}