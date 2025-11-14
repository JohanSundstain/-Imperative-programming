#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int pow_(int a, int n)
{
    int sum = 1;
    if (n == 0) return 1;
    for (int i = 0; i < n; i++)
    {
        sum = sum * a;
    }
    return sum;
}

int main()
{
    FILE* out = fopen("output.txt", "w");
    FILE* in = fopen("input.txt", "r");

    int n;
    fscanf(in, "%d\n", &n);
    int c = 0, dec_num = 0;
    int j = 0;

    for (int i = 0; i < n; i++)
    {
        c = getc(in);
        if (c == '1')
        {
            dec_num += pow_(2, j);
        }
        j++;
        if (j > 7)
        {
            fprintf(out, "%d ", dec_num);
            dec_num = 0;
            j = 0;
        }
    }
    if (n % 8 != 0)
    {
        fprintf(out, "%d ", dec_num);
    }
    return 0;
}