#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>


typedef unsigned char byte;
typedef long long int int64_t;

static byte* byte_arr;


int str_len(const char* str)
{
	register int i = 0;
	while (*str++ != '\0') i++;
	return i;
}

enum type_shift
{
	null_s = 0,
	bool_s = 1,
	int_s = 4,
	double_s = 8,
	int64_s = 8
};

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);
	int size;
	fread(&size, sizeof(int), 1, stdin);

	byte_arr = (byte*)malloc(sizeof(byte) * (size - int_s));

	fread(byte_arr, sizeof(byte), size, stdin);
	char* field_name;

	printf("{\n");

	for (int i = 0; i < size - int_s - 1;)
	{
		switch (byte_arr[i])
		{
		case 1:
		{
			field_name = &byte_arr[++i];
			printf("\t\"%s\": ", field_name);
			i += str_len(field_name) + 1;
			double* d_var = &byte_arr[i];
			printf("%0.15g", *d_var);
			i += double_s;
			break;

		}
		case 2:
		{
			field_name = &byte_arr[++i];
			printf("\t\"%s\": ", field_name);
			i += str_len(field_name) + 1;
			int* len = &byte_arr[i];
			i += int_s;
			char* c_var = &byte_arr[i];
			printf("\"%s\"", c_var);
			i += *len;
			break;
		}
		case 8:
		{
			field_name = &byte_arr[++i];
			printf("\t\"%s\": ", field_name);
			i += str_len(field_name) + 1;
			byte* b_var = &byte_arr[i];
			*b_var == 0 ? printf("false") : printf("true");
			i += bool_s;
			break;
		}
		case 10:
		{
			field_name = &byte_arr[++i];
			printf("\t\"%s\": null", field_name);
			i += str_len(field_name) + 1;
			break;
		}
		case 16:
		{
			field_name = &byte_arr[++i];
			printf("\t\"%s\": ", field_name);
			i += str_len(field_name) + 1;
			int* i_val = &byte_arr[i];
			printf("%d", *i_val);
			i += int_s;
			break;
		}
		case 18:
		{
			field_name = &byte_arr[++i];
			printf("\t\"%s\": ", field_name);
			i += str_len(field_name) + 1;
			int64_t* i64_val = &byte_arr[i];
			printf("%lld", *i64_val);
			i += int64_s;
			break;
		}
		default: break;
		}
		if (i != size - int_s - 1) printf(",\n");
	}

	printf("\n}");

	return 0;
}