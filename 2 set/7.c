#include <stdio.h>
#include <stdlib.h>

int main()
{
    FILE* out = fopen("output.txt", "w");
    FILE* in = fopen("input.txt", "r");

    int l, r, k;
    int count = 0;
    fscanf(in, "%d %d %d", &l, &r, &k);

    for (int a1 = l; a1 <= r - k + 1; a1++)
    {
        int limit = (r - a1) / (k - 1);
        for (int i = 1; i <= limit; i++)
        {
            if ((a1 + i * (k - 1)) <= r && (a1 + i * (k)) > r)
            {
                count++;
            }
        }
    }

    fprintf(out, "%d", count);
    return 0;
}