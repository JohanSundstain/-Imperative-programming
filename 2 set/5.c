#include <stdio.h>

int main()
{
    FILE* out = fopen("output.txt", "w");

    freopen("input.txt", "r", stdin);

    int words = 0;
    int c;
    while ((c = getc(stdin)) != '\n')
    {
        if (c == '.')
        {
            while (c == '.' && c != '\n') c = getc(stdin);
            ungetc(c, stdin);
            printf("%c\n", c);
        }
        else
        {
            while (c != '.' && c != '\n') c = getc(stdin);
            ungetc(c, stdin);
            words++;
            printf("%c\n", c);
        }
    }

    fprintf(out, "%d", words);

    return 0;
}