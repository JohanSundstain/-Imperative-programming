#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

struct relation
{
    int x;
    int y;
};

static struct relation set[90000];
static int n, c;
static int arrX[300] = { 0 }, arrY[300] = { 0 };


void fill_arr()
{
    for (int i = 0; i < c; i++)
    {
        arrX[set[i].x - 1]++;
        arrY[set[i].y - 1]++;
    }
}

int is_function()
{
    for (int i = 0; i < n; i++)
    {
        if (arrX[i] > 1)
        {
            return 0;
        }
    }
    return 1;
}

int is_defined()
{
    for (int i = 0; i < n; i++)
    {
        if (arrX[i] == 0)
        {
            return 0;
        }
    }
    return 1;
}

int is_injectivity()
{
    for (int i = 0; i < n; i++)
    {
        if (arrY[i] > 1)
        {
            return 0;
        }
    }
    return 1;
}

int is_surjection()
{
    int count;
    for (int i = 0; i < c; i++)
    {
        count = 0;
        for (int j = 0; j < c; j++)
        {
            if (set[i].x == set[j].y) count++;
        }
        if (count > 1 || count == 0) return 0;
    }
    return 1;
}

int main()
{
    FILE* in = fopen("input.txt", "r");
    FILE* out = fopen("output.txt", "w");

    fscanf(in, "%d %d\n", &n, &c);

    for (int i = 0; i < c; i++)
    {
        fscanf(in, "%d %d\n", &set[i].x, &set[i].y);
    }

    fill_arr();

    if (is_function())
    {
        fprintf(out, "%d ", 1);

        if (is_defined())
        {
            fprintf(out, "%d ", 2);
        }

        if (is_injectivity())
        {
            fprintf(out, "%d ", 3);
        }

        if (is_surjection())
        {
            fprintf(out, "%d ", 4);
        }

        if (is_surjection() && is_injectivity())
        {
            fprintf(out, "%d", 5);
        }

    }
    else
    {
        fprintf(out, "%d", 0);
    }

    return 0;
}