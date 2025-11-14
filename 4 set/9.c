#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#define BYTES 256

static int ASCII[BYTES];

void m_ones()
{
	for (register int i = 0; i < BYTES; i++) ASCII[i] = -1;
}

int find_str(char* buff, char* key)
{
	m_ones();
	int len_key = strlen(key);
	int len_buff = strlen(buff);
	for (int i = 0; i < len_key - 1; i++)
	{
		ASCII[key[i]] = len_key - i - 1;
	}

	for (int i = len_key - 1; i < len_buff;)
	{
		int j, count = i;
		for (j = len_key - 1; j >= 0; j--)
		{
			if (buff[count] != key[j])
			{
				if (ASCII[buff[count]] == -1) i += len_key;
				else i += ASCII[buff[count]];
				break;
			}
			count--;
		}
		if (j == -1) return i;
	}

	return NULL;
}

void fill_str(char* str1, char* str2)
{
	int i;
	for (i = 0; i < strlen(str2) - 1; i++)
	{
		str1[i] = str2[i];
	}
	str1[i] = '\0';
}

static int apta = 0, aptb = 0, aptc = 0;
void find_actual_time(int a, int b, int c)
{
	int flag = 0;
	if (c > aptc)
	{
		aptc = c - aptc;
	}
	else
	{
		flag = 1;
		aptc = (c + 1000) - aptc;
	}

	if (flag)
	{
		b -= 1;
		flag = 0;
	}

	if (b > aptb)
	{
		aptb = b - aptb;
	}
	else
	{
		flag = 1;
		aptb = (b + 1000) - aptb;
	}

	if (flag)
	{
		a -= 1;
		flag = 0;
	}

	apta = a - apta;

}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	char buff[256];
	char video_name[256];
	char last_decoded[256];

	// Actual Playback Time A, B, C

	// Total decode time
	double tdt = 0.0;
	double min = 1000.0, max = -1.0;

	int is_in_block = 0;
	int count_of_frames = 0;
	double pd = 0.0, ctrgb = 0.0;

	int line = 0;

	while (fgets(buff, 256, stdin))
	{
		int index = 0;
		line++;
		if ((index = find_str(buff, "Opened file ")) != NULL)
		{
			fill_str(video_name, &buff[index + 1]);
		}

		if (find_str(buff, "first") != NULL)
		{
			sscanf(buff, "%d.%d.%d:", &apta, &aptb, &aptc);
			is_in_block = 1;
		}

		if (find_str(buff, "ended") != NULL)
		{
			int a, b, c;
			sscanf(buff, "%d.%d.%d:", &a, &b, &c);

			find_actual_time(a, b, c);

			printf("Video \"%s\":\n"
				, video_name);
			printf("  Total frames: %d\n"
				, count_of_frames);
			printf("  Total decode time: %.3lf ms\n"
				, tdt);
			printf("  Actual playback time: %d%03d.%03d ms\n"
				, apta, aptb, aptc);
			printf("  Min/avg/max decode time: %.3lf/%.3lf/%.3lf ms\n"
				, min, (tdt) / ((double)count_of_frames), max);
			printf("\n");

			// Change global var
			tdt = 0.0;
			is_in_block = 0;
			count_of_frames = 0;
			min = 1000.0, max = -1.0;
		}

		if (is_in_block)
		{
			if ((index = find_str(buff, "Packet decoded in")) != NULL)
			{
				fill_str(last_decoded, &buff[index + 1]);
			}

			if ((index = find_str(buff, "Discarded")) != NULL)
			{
				tdt -= pd;
			}

			if ((index = find_str(buff, "Converted to RGBA in")) != NULL)
			{

				sscanf(&buff[index + 1], " %lf", &ctrgb);
				tdt += ctrgb;

				sscanf(last_decoded, " %lf", &pd);
				tdt += pd;

				count_of_frames++;

				if (pd + ctrgb > max)
				{
					max = pd + ctrgb;
				}
				if (pd + ctrgb < min)
				{
					min = pd + ctrgb;
				}
			}
		}
	}
	return 0;
}