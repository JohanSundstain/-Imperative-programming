#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 5000

int main()
{
    FILE* in = fopen("input.txt", "r");
    FILE* out = fopen("output.txt", "w");
    int n;
    fscanf(in, "%d", &n);

    if (n >= 2 && n <= 5000)
    {
        int arr[MAX_SIZE];

        for (int i = 0; i < MAX_SIZE; i++)
        {
            arr[i] = i;
        }

        for (int i = 2; i < MAX_SIZE; i++)
        {
            if (arr[i] != -1)
            {

                for (int j = i * i; j <= MAX_SIZE; j += i)
                {
                    arr[j] = -1;
                }
            }
        }

        for (int i = 2; i <= n; i++)
        {
            if (arr[i] != -1)   fprintf(out, "%d\n", arr[i]);
        }

    }


    return 0;
}