#include <stdio.h>
#include <stdlib.h>

int main()
{
    FILE* out = fopen("output.txt", "w");
    FILE* in = fopen("input.txt", "r");

    int n;
    fscanf(in, "%d\n", &n);
    int* arr = (int*)malloc(sizeof(int) * n);
    int* arr2 = (int*)malloc(sizeof(int) * n);

    for (int i = 0; i < n; i++)
    {
        fscanf(in, "%d ", &arr[i]);
        arr2[i] = 0;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j += (i + 1))
        {
            arr2[i] += arr[j];
        }
        printf("%d\n", arr2[i]);
        fscanf(out, "%d\n", arr2[i]);
    }

    return 0;
}