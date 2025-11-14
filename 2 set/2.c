#include <stdio.h>

int compare_str(char* str1, char* str2)
{
    int i = 0;
    while (str1[i] == str2[i])
    {
        if (str1[i++] == '\0')
        {
            return 0;
        }
    }

    return str1[i] - str2[i];
}

int main()
{
    FILE* in = fopen("input.txt", "r");
    FILE* out = fopen("output.txt", "w");

    char weekName[3];
    fscanf(in, "%s", weekName);
    int numOfday;
    if (compare_str(weekName, "Mon") == 0)
    {
        numOfday = 1;
    }
    else if (compare_str(weekName, "Tue") == 0)
    {
        numOfday = 2;
    }
    else if (compare_str(weekName, "Wed") == 0)
    {
        numOfday = 3;
    }
    else if (compare_str(weekName, "Thu") == 0)
    {
        numOfday = 4;
    }
    else if (compare_str(weekName, "Fri") == 0)
    {
        numOfday = 5;
    }
    else if (compare_str(weekName, "Sat") == 0)
    {
        numOfday = 6;
    }
    else
    {
        numOfday = 7;
    }

    fprintf(out, "%d", numOfday);
    return 0;
}