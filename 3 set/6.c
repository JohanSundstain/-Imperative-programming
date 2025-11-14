#include <stdio.h>
#define MAX 200000

static int setA[MAX];
static int setB[MAX];

int main()
{
    FILE* in = fopen("input.txt", "r");
    FILE* out = fopen("output.txt", "w");

    int n, el;
    fscanf(in, "%d\n", &n);
    for (int i = 0; i < n; i++)
    {
        fscanf(in, "%d ", &el);
        setA[el]++;
    }
    fscanf(in, "%d\n", &n);
    for (int i = 0; i < n; i++)
    {
        fscanf(in, "%d ", &el);
        setB[el]++;
    }

    int c = 0;
    for (int i = 0; i < MAX; i++)
    {
        if (setA[i] != 0 && setB[i] == 0)
        {
            setA[c++] = i;
        }
    }

    fprintf(out, "%d\n", c);
    for (int i = 0; i < c; i++)
    {
        fprintf(out, "%d ", setA[i]);
    }

    return 0;
}