#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char num_buff[3];
static int arr[3] = { -1 };

short is_digit(char c)
{
	if (c <= '9' && c >= '0') return 1;
	return 0;
}

int str_to_int()
{
	int x = 0;
	for (int i = 0; i < strlen(num_buff); i++)
	{
		x = x * 10 + (int)(num_buff[i] - 48);
	}
	num_buff[0] = '\0';
	num_buff[1] = '\0';
	return x;
}

int fill_arr(char* str)
{
	int count = 0;

	for (int i = 0; i < strlen(str);)
	{
		int n = 0;
		if (is_digit(str[i]))
		{
			while (is_digit(str[i]) && str[i] != EOF)
			{
				num_buff[n++] = str[i++];
			}
			arr[count++] = str_to_int();
		}
		else
		{
			while (!is_digit(str[i]) && str[i] != EOF)
			{
				if (str[i++] == '|')
				{
					return 0;
				}
			}
		}
	}

	if (arr[0] > 23 || arr[1] > 59 || arr[2] > 59) return 0;

	return 1;
}

int readTime(char* iStr, int* oHours, int* oMinutes, int* oSeconds)
{
	if (fill_arr(iStr))
	{
		if (oMinutes == NULL && oSeconds == NULL)
		{
			if (arr[0] <= 23)
			{
				*oHours = arr[0];
				printf("1 %d\n", *oHours);
			}
			else
			{
				return 0;
			}
		}
		else if (oSeconds == NULL)
		{
			if (arr[0] <= 23 && arr[1] <= 59)
			{
				*oHours = arr[0];
				*oMinutes = arr[1];
				printf("1 %d %d\n", *oHours, *oMinutes);
			}
			else
			{
				return 0;
			}
		}
		else
		{
			if (arr[0] <= 23 && arr[1] <= 59 && arr[2] <= 59)
			{
				*oHours = arr[0];
				*oMinutes = arr[1];
				*oSeconds = arr[2];
				printf("1 %d %d %d\n", *oHours, *oMinutes, *oSeconds);
			}
			else
			{
				return 0;
			}
		}

	}
	else
	{
		return 0;
	}
	return 1;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int hour, minutes, seconds;

	char buff[32] = { '\0' };
	fgets(buff, 32, stdin);

	int res = readTime(buff, &hour, &minutes, &seconds);
	res = readTime(buff, &hour, &minutes, NULL);
	res = readTime(buff, &hour, NULL, NULL);
	if (res == 0)
	{
		printf("0 -1 -1 -1\n");
		printf("0 -1 -1\n");
		printf("0 -1\n");
	}

	return 0;
}