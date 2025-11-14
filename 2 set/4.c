#include <stdio.h>

#define max(a,b) (a > b ? a : b)
#define min(a,b) (a < b ? a : b)

static int d1, d2;

void write_tO_new_shape(int a, int b)
{
    d1 = max(a, b);
    d2 = min(a, b);
}

void swapToMax(int* a, int* b)
{
    if ((*a) >= (*b)) return;
    int t = (*a);
    (*a) = (*b);
    (*b) = t;
}

void swap(int* a, int* b)
{
    int t = (*a);
    (*a) = (*b);
    (*b) = t;
}

int main()
{
    FILE* in = fopen("input.txt", "r");
    FILE* out = fopen("output.txt", "w");

    int a1, a2, b1, b2, c1, c2;

    fscanf(in, "%d %d %d %d %d %d", &a1, &a2, &b1, &b2, &c1, &c2);
    // Turn all shapes on a biger side
    swapToMax(&a1, &a2);
    swapToMax(&b1, &b2);
    swapToMax(&c1, &c2);

    write_tO_new_shape(b1 + c1, max(b2, c2));
    if (d1 <= a1 && d2 <= a2)
    {
        fprintf(out, "YES");
        goto end;
    }
    swap(&b1, &b2);
    write_tO_new_shape(b1 + c1, max(b2, c2));
    if (d1 <= a1 && d2 <= a2)
    {
        fprintf(out, "YES");
        goto end;
    }
    swap(&b1, &b2);
    swap(&c1, &c2);
    write_tO_new_shape(b1 + c1, max(b2, c2));
    if (d1 <= a1 && d2 <= a2)
    {
        fprintf(out, "YES");
        goto end;
    }
    swap(&b1, &b2);
    write_tO_new_shape(b1 + c1, max(b2, c2));
    if (d1 <= a1 && d2 <= a2)
    {
        fprintf(out, "YES");
        goto end;
    }
    else
    {
        fprintf(out, "NO");
        goto end;
    }

end:
    return 0;
}