#include <stdio.h>

int main()
{
    FILE* out = fopen("output.txt", "w");

    freopen("input.txt", "r", stdin);

    int c = ' ';
    while ((c = getchar()) != EOF)
    {
        if (c == '/')
        {
            int prev_c = c;
            c = getchar();
            if (c == '/')
            {
                do
                {
                    c = getchar();
                    if (c == '\n') fprintf(out, "%c", c);
                } while (c != '\n' && c != EOF && c != '\r');
            }
            else if (c == '*')
            {
                c = getchar();
                if (c == '\n') fprintf(out, "%c", c);
                do
                {
                    prev_c = c;
                    c = getchar();
                    if (c == '\n') fprintf(out, "%c", c);
                } while ((c != '/' || prev_c != '*') && c != EOF);
            }
            else
            {
                ungetc(c, stdin);
                fprintf(out, "%c", prev_c);
            }
        }
        else
        {
            fprintf(out, "%c", c);
        }
    }
    return 0;
}