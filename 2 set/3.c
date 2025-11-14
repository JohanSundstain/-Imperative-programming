#include <stdio.h>

#define sign(x) (x == 0 ? 0 : x > 0 ? 1 : -1)
#define sum(a,b,c) (a+b+c)

int main()
{
    FILE* in = fopen("input.txt", "r");
    FILE* out = fopen("output.txt", "w");

    double negatives = 0, zeros = 0, positives = 0;
    int num = 0, n;
    fscanf(in, "%d\n", &n);
    for (int i = 0; i < n; i++)
    {
        fscanf(in, "%d ", &num);
        switch (sign(num))
        {
        case 0: zeros++; break;
        case 1: positives++; break;
        case -1: negatives++; break;
        default: break;
        }
    }

    fprintf(out, "%0.5lf %0.5lf %0.5lf",
        negatives / sum(zeros, positives, negatives),
        zeros / sum(zeros, positives, negatives),
        positives / sum(zeros, positives, negatives)
    );
    return 0;
}