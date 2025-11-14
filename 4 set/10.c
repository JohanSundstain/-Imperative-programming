#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char buff[128] = { '\0' };
char* res[128];
int ptr_res;

char* num_str[] =
{
	{"odna "}, // 0
	{"dve "}, // 1 
	{"tri "}, // 2
	{"chetyre "}, // 3
	{"pyat' "}, // 4
	{"shest' "}, // 5
	{ "sem' "}, // 6
	{"vosem' "}, // 7
	{"devyat' "}, // 8
	{"desyat' "}, // 9
	{"odinnadtsat' "}, // 10
	{ "dvenadtsat' "}, // 11
	{"trinadtsat' "}, // 12
	{"chetyrnadtsat' "}, // 13
	{"pyatnadtsat' "}, // 14
	{"shestnadtsat' "}, // 15
	{"semnadtsat' "}, // 16
	{"vosemnadtsat' "}, // 17
	{"devyatnadtsat' "}, // 18
	{"dvadtsat' "}, // 19
	{"tridtsat' "}, // 20
	{"sorok "}, // 21 
	{"pyat'desyat "}, // 22
	{"shest'desyat "}, // 23
	{"sem'desyat "}, // 24
	{"vosem'desyat "}, // 25
	{"devyanosto "}, // 26
	{"sto "}, // 27
	{"dvesti "}, // 28
	{"trista "}, // 29
	{"chetyresta "}, // 30 
	{"pyat'sot "}, // 31
	{"shest'sot "}, // 32
	{"sem'sot "}, // 33
	{"vosem'sot "}, // 34
	{"devyat'sot "}, // 35
	{"odin "}, // 36
	{"dva "}, // 37
};

char* ones[] =
{
	{"strok"},
	{"stroka"},
	{"stroki"}
};
// 97, 98 ,99
char* thousands[] =
{
	{"tysyacha "},
	{"tysyachi "},
	{"tysyach "}
};

// 100,101,102
char* millions[] = {
	{"million "},
	{"milliona "},
	{"millionov "},
};

void str_cpy(char* dest, char* source)
{
	int i = 0;
	for (; i < strlen(source); i++)
	{
		dest[i] = source[i];
	}
	dest[i] = '\0';
}

void write_word(const char* word)
{
	res[ptr_res] = (char*)malloc(sizeof(char) * (strlen(word) + 1));
	str_cpy(res[ptr_res++], word);
}


void print_words(int n)
{
	ptr_res = 0;

	int count = 0;
	int last_index = -1;

	if (n <= 9 && n > 6)
	{
		if (n == 9)
		{
			switch (buff[count++])
			{
			case '1': write_word(num_str[27]); last_index = 27; break;
			case '2': write_word(num_str[28]); last_index = 28; break;
			case '3': write_word(num_str[29]); last_index = 29; break;
			case '4': write_word(num_str[30]); last_index = 30; break;
			case '5': write_word(num_str[31]); last_index = 31; break;
			case '6': write_word(num_str[32]); last_index = 32; break;
			case '7': write_word(num_str[33]); last_index = 33; break;
			case '8': write_word(num_str[34]); last_index = 34; break;
			case '9': write_word(num_str[35]); last_index = 35; break;
			default: break;
			}
			n--;
		}

		if (n == 8)
		{
			if (buff[count] == '1')
			{
				switch (buff[++count])
				{
				case '0': write_word(num_str[9]);  last_index = 9; break;
				case '1': write_word(num_str[10]); last_index = 10; break;
				case '2': write_word(num_str[11]); last_index = 11; break;
				case '3': write_word(num_str[12]); last_index = 12; break;
				case '4': write_word(num_str[13]); last_index = 13; break;
				case '5': write_word(num_str[14]); last_index = 14; break;
				case '6': write_word(num_str[15]); last_index = 15; break;
				case '7': write_word(num_str[16]); last_index = 16; break;
				case '8': write_word(num_str[17]); last_index = 17; break;
				case '9': write_word(num_str[18]); last_index = 18; break;
				default: break;
				}
				n -= 2;
				count++;
			}
			else
			{
				switch (buff[count++])
				{
				case '2': write_word(num_str[19]); last_index = 19; break;
				case '3': write_word(num_str[20]); last_index = 20; break;
				case '4': write_word(num_str[21]); last_index = 21; break;
				case '5': write_word(num_str[22]); last_index = 22; break;
				case '6': write_word(num_str[23]); last_index = 23; break;
				case '7': write_word(num_str[24]); last_index = 24; break;
				case '8': write_word(num_str[25]); last_index = 25; break;
				case '9': write_word(num_str[26]); last_index = 26; break;
				default: break;
				}
				n--;
			}
		}

		if (n == 7)
		{
			switch (buff[count++])
			{
			case '1': write_word(num_str[36]); last_index = 36; break;
			case '2': write_word(num_str[37]); last_index = 37; break;
			case '3': write_word(num_str[2]); last_index = 2; break;
			case '4': write_word(num_str[3]); last_index = 3; break;
			case '5': write_word(num_str[4]); last_index = 4; break;
			case '6': write_word(num_str[5]); last_index = 5; break;
			case '7': write_word(num_str[6]); last_index = 6; break;
			case '8': write_word(num_str[7]); last_index = 7; break;
			case '9': write_word(num_str[8]); last_index = 8; break;
			default: break;
			}
			n--;
		}

	}

	if (last_index != -1)
	{
		if (last_index == 36)
		{
			write_word(millions[0]);
			last_index = 100;
		}
		else if (last_index == 37 || last_index >= 2 && last_index <= 3)
		{
			write_word(millions[1]);
			last_index = 101;
		}
		else
		{
			write_word(millions[2]);
			last_index = 102;
		}
		last_index = -1;
	}

	if (n <= 6 && n > 3)
	{

		if (n == 6)
		{
			switch (buff[count++])
			{
			case '1': write_word(num_str[27]); last_index = 27; break;
			case '2': write_word(num_str[28]); last_index = 28; break;
			case '3': write_word(num_str[29]); last_index = 29; break;
			case '4': write_word(num_str[30]); last_index = 30; break;
			case '5': write_word(num_str[31]); last_index = 31; break;
			case '6': write_word(num_str[32]); last_index = 32; break;
			case '7': write_word(num_str[33]); last_index = 33; break;
			case '8': write_word(num_str[34]); last_index = 34; break;
			case '9': write_word(num_str[35]); last_index = 35; break;
			default: break;
			}
			n--;
		}

		if (n == 5)
		{
			if (buff[count] == '1')
			{
				switch (buff[++count])
				{
				case '0': write_word(num_str[9]);  last_index = 9; break;
				case '1': write_word(num_str[10]); last_index = 10; break;
				case '2': write_word(num_str[11]); last_index = 11; break;
				case '3': write_word(num_str[12]); last_index = 12; break;
				case '4': write_word(num_str[13]); last_index = 13; break;
				case '5': write_word(num_str[14]); last_index = 14; break;
				case '6': write_word(num_str[15]); last_index = 15; break;
				case '7': write_word(num_str[16]); last_index = 16; break;
				case '8': write_word(num_str[17]); last_index = 17; break;
				case '9': write_word(num_str[18]); last_index = 18; break;
				default: break;
				}
				n -= 2;
				count++;
			}
			else
			{
				switch (buff[count++])
				{
				case '2': write_word(num_str[19]); last_index = 19; break;
				case '3': write_word(num_str[20]); last_index = 20; break;
				case '4': write_word(num_str[21]); last_index = 21; break;
				case '5': write_word(num_str[22]); last_index = 22; break;
				case '6': write_word(num_str[23]); last_index = 23; break;
				case '7': write_word(num_str[24]); last_index = 24; break;
				case '8': write_word(num_str[25]); last_index = 25; break;
				case '9': write_word(num_str[26]); last_index = 26; break;
				default: break;
				}
				n--;
			}
		}

		if (n == 4)
		{
			switch (buff[count++])
			{
			case '1': write_word(num_str[0]); last_index = 0; break;
			case '2': write_word(num_str[1]); last_index = 1; break;
			case '3': write_word(num_str[2]); last_index = 2; break;
			case '4': write_word(num_str[3]); last_index = 3; break;
			case '5': write_word(num_str[4]); last_index = 4; break;
			case '6': write_word(num_str[5]); last_index = 5; break;
			case '7': write_word(num_str[6]); last_index = 6; break;
			case '8': write_word(num_str[7]); last_index = 7; break;
			case '9': write_word(num_str[8]); last_index = 8; break;
			default: break;
			}
			n--;
		}

	}

	if (last_index != -1)
	{
		if (last_index == 0)
		{
			write_word(thousands[0]);
			last_index = 97;
		}
		else if (last_index >= 1 && last_index <= 3)
		{
			write_word(thousands[1]);
			last_index = 98;
		}
		else
		{
			write_word(thousands[2]);
			last_index = 99;
		}
		last_index = -1;
	}

	if (n <= 3)
	{
		if (n == 3)
		{
			switch (buff[count++])
			{
			case '1': write_word(num_str[27]); last_index = 27; break;
			case '2': write_word(num_str[28]); last_index = 28; break;
			case '3': write_word(num_str[29]); last_index = 29; break;
			case '4': write_word(num_str[30]); last_index = 30; break;
			case '5': write_word(num_str[31]); last_index = 31; break;
			case '6': write_word(num_str[32]); last_index = 32; break;
			case '7': write_word(num_str[33]); last_index = 33; break;
			case '8': write_word(num_str[34]); last_index = 34; break;
			case '9': write_word(num_str[35]); last_index = 35; break;
			default: break;
			}
			n--;
		}

		if (n == 2)
		{
			if (buff[count] == '1')
			{
				switch (buff[++count])
				{
				case '0': write_word(num_str[9]);  last_index = 9; break;
				case '1': write_word(num_str[10]); last_index = 10; break;
				case '2': write_word(num_str[11]); last_index = 11; break;
				case '3': write_word(num_str[12]); last_index = 12; break;
				case '4': write_word(num_str[13]); last_index = 13; break;
				case '5': write_word(num_str[14]); last_index = 14; break;
				case '6': write_word(num_str[15]); last_index = 15; break;
				case '7': write_word(num_str[16]); last_index = 16; break;
				case '8': write_word(num_str[17]); last_index = 17; break;
				case '9': write_word(num_str[18]); last_index = 18; break;
				default: break;
				}
				n -= 2;
			}
			else
			{
				switch (buff[count++])
				{
				case '2': write_word(num_str[19]); last_index = 19; break;
				case '3': write_word(num_str[20]); last_index = 20; break;
				case '4': write_word(num_str[21]); last_index = 21; break;
				case '5': write_word(num_str[22]); last_index = 22; break;
				case '6': write_word(num_str[23]); last_index = 23; break;
				case '7': write_word(num_str[24]); last_index = 24; break;
				case '8': write_word(num_str[25]); last_index = 25; break;
				case '9': write_word(num_str[26]); last_index = 26; break;
				default: break;
				}
				n--;
			}
		}

		if (n == 1)
		{
			switch (buff[count++])
			{
			case '1': write_word(num_str[0]); last_index = 0; break;
			case '2': write_word(num_str[1]); last_index = 1; break;
			case '3': write_word(num_str[2]); last_index = 2; break;
			case '4': write_word(num_str[3]); last_index = 3; break;
			case '5': write_word(num_str[4]); last_index = 4; break;
			case '6': write_word(num_str[5]); last_index = 5; break;
			case '7': write_word(num_str[6]); last_index = 6; break;
			case '8': write_word(num_str[7]); last_index = 7; break;
			case '9': write_word(num_str[8]); last_index = 8; break;
			default: break;
			}
			n--;
		}

		if (last_index == 0)
		{
			write_word(ones[1]);
		}
		else if (last_index >= 1 && last_index <= 3)
		{
			write_word(ones[2]);
		}
		else
		{
			write_word(ones[0]);
		}
	}

	for (int i = 0; i < ptr_res; i++)
	{
		printf("%s", res[i]);
	}
	printf("\n");

	return;
}

int main()
{

	freopen("input.txt", "r", stdin);
	//freopen("output.txt", "w", stdout);

	int n;

	scanf("%d\n", &n);

	for (int i = 0; i < n; i++)
	{
		fgets(buff, 32, stdin);

		if (buff[strlen(buff) - 1] == '\n')
		{
			buff[strlen(buff) - 1] = '\0';
		}
		int len = strlen(buff);
		print_words(len);
	}

	return 0;
}