#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char res[2048];
static int ptr = 0;

int pow_(int a, int n)
{
    int res = 1;
    for (int i = 0; i < n; i++)
    {
        res *= a;
    }
    return res;
}

int to_dec(char* stream, int from)
{
    int c = strlen(stream);
    int res = 0;
    for (int i = 0; i < c; i++)
    {
        if (stream[i] >= 'a' && stream[i] <= 'z')
        {
            res += pow_(from, c - 1 - i) * ((int)stream[i] - 87);
        }
        else
        {
            res += pow_(from, c - 1 - i) * ((int)stream[i] - 48);
        }
    }
    return res;
}

char* from_dec(int num, int to)
{
    while (num > 0)
    {
        int remainder = num % to;
        res[ptr++] = remainder < 10 ? (char)(remainder + 48) : (char)(remainder + 87);
        num /= to;
    }
}

int main()
{
    FILE* in = fopen("input.txt", "r");
    FILE* out = fopen("output.txt", "w");

    int from, to;

    fscanf(in, "%d %d ", &from, &to);
    char buff[2048] = { '\0' };

    int c, ind = 0;
    while ((c = getc(in)) != EOF && c != '\n' && c != ' ')
    {
        buff[ind++] = c;
    }
    //fgets(buff, 2048, in);
    int num = to_dec(buff, from);
    from_dec(num, to);

    for (int i = ptr - 1; i >= 0; i--)
    {
        fprintf(out, "%c", res[i]);
    }

    return 0;
}