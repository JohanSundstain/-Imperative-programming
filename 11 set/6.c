#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct
{
	double exp;
	double power;
	double logPower;
}formula;

int isElem(const char* _Str, const char _Simbol)
{
	for (int i = 0; _Str[i] != '\0'; i++)
	{
		if (_Str[i] == _Simbol) return i;
	}

	return -1;
}

int compareForm(formula* _Form1, formula* _Form2)
{
	if (_Form1->exp > _Form2->exp && _Form1->exp != 1)
	{
		return 1;
	}
	else if (_Form1->exp < _Form2->exp && _Form2->exp != 1)
	{
		return -1;
	}

	if (_Form1->power > _Form2->power)
	{
		return 1;
	}
	else if (_Form1->power < _Form2->power)
	{
		return -1;
	}

	if (_Form1->logPower > _Form2->logPower)
	{
		return 1;
	}
	else if (_Form1->logPower < _Form2->logPower)
	{
		return -1;
	}

	return 0;
}

inline fillStructures(formula* _Form1, formula* _Form2)
{
	_Form1->exp = -1;
	_Form1->logPower = -1;
	_Form1->power = -1;
	_Form2->exp = -1;
	_Form2->logPower = -1;
	_Form2->power = -1;
}

void parse(const char* _Str, formula* _Form)
{
	char sep[5] = "( )";
	char* word;
	word = strtok(_Str, sep);
	while (word != NULL)
	{
		word = strtok(NULL, &sep);
		if (word == NULL)
		{
			break;
		}
		if (isdigit(word[0]))
		{
			sscanf(word, "%lf", &_Form->exp);
		}
		if (word[0] == 'N')
		{
			int idx = isElem(word, '^');
			if (idx == -1)
			{
				_Form->power = 1;
			}
			else
			{
				sscanf(word, "N^%lf", &_Form->power);
				if (_Form->power == 0)
				{
					_Form->power = -1;
				}
			}
		}
		if (word[0] == 'l')
		{
			int idx = isElem(word, '^');
			if (idx == -1)
			{
				_Form->logPower = 1;
			}
			else
			{
				sscanf(word, "logN^%lf", &_Form->logPower);
				if (_Form->logPower == 0)
				{
					_Form->logPower = -1;
				}
			}
		}
	}

}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	char buffStr1[64];
	char buffStr2[64];

	formula first, second;

	int n;
	scanf("%d\n", &n);
	for (int i = 0; i < n; i++)
	{
		fillStructures(&first, &second);
		fgets(buffStr1, 64, stdin);
		fgets(buffStr2, 64, stdin);
		parse(buffStr1, &first);
		parse(buffStr2, &second);
		int res = compareForm(&first, &second);
		printf("%d\n", res);

	}

	return 0;
}