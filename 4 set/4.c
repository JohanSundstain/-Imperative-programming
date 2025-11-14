#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

static int line = 0;

int calcLetters(char* iStr, int* oLowerCnt, int* oUpperCnt, int* oDigitsCnt)
{
	line++;
	int n = strlen(iStr);
	for (int i = 0; i < n; i++)
	{
		if (iStr[i] >= 'a' && iStr[i] <= 'z')
		{
			(*oLowerCnt)++;
		}
		else if (iStr[i] >= 'A' && iStr[i] <= 'Z')
		{
			(*oUpperCnt)++;
		}
		else if (iStr[i] >= '0' && iStr[i] <= '9')
		{
			(*oDigitsCnt)++;
		}
	}
	return n - 1;
}

int main()
{
	FILE* in = fopen("input.txt", "r");
	//freopen("output.txt", "w", stdout);

	int lower = 0, upper = 0, digits = 0;

	char buff[256] = { '\0' };
	while (fgets(buff, 256, in) != NULL)
	{
		int all_simb = calcLetters(buff, &lower, &upper, &digits);
		printf("Line %d has %d chars: %d are letters (%d lower, %d upper), %d are digits.\n",
			line, all_simb, lower + upper, lower, upper, digits);

		lower = upper = digits = 0;
	}

	return 0;
}