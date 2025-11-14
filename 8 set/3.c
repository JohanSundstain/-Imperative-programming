#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long int uint64_t;
typedef unsigned char byte;

#pragma pack(push, 1)
typedef struct File_s
{
	byte name[21];
	uint64_t size;
	byte is_dir;
	uint64_t created;
	uint64_t changed;
	byte is_hiden;
}File;
#pragma pack(pop)

static File files[1000];
static int ptr_file = 0;

int str_cmp(const char* first, const char* second)
{
	while (*first++ == *second++);
	return *(--first) - *(--second);
}

int main()
{
	freopen("input.txt", "rb", stdin);
	freopen("output.txt", "wb", stdout);

	int n;
	uint64_t time_create;
	uint64_t time_modified;

	fread(&n, sizeof(int), 1, stdin);
	fread(&time_create, sizeof(uint64_t), 1, stdin);
	fread(&time_modified, sizeof(uint64_t), 1, stdin);

	while (fread(&files[ptr_file], sizeof(File), 1, stdin)) ptr_file++;

	int left = 0, right = ptr_file - 1;
	while (left <= right)
	{
		for (int i = left; i < right; i++)
		{
			if (str_cmp(files[i].name, files[i + 1].name) > 0)
			{
				File tmp = files[i];
				files[i] = files[i + 1];
				files[i + 1] = tmp;
			}
		}
		right--;

		for (int i = right; i > left; i--)
		{
			if (str_cmp(files[i].name, files[i - 1].name) < 0)
			{
				File tmp = files[i];
				files[i] = files[i - 1];
				files[i - 1] = tmp;
			}
		}
		left++;

	}

	for (int i = 0; i < ptr_file; i++)
	{
		if (files[i].is_hiden == 0 && files[i].is_dir == 0
			&& files[i].created >= time_create && files[i].changed <= time_modified)
		{
			fwrite(&files[i], sizeof(File), 1, stdout);
		}
	}


	return 0;
}