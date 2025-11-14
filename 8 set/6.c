#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char byte;

static byte bytes_arr[2000000] = { 0 };
static int n;

static byte mask = 248;

int is_first(int curr_pos)
{
    byte mask_byte = bytes_arr[curr_pos] & mask;

    if (mask_byte >= 0 && mask_byte < 128)
    {
        return 1;
    };
    if (mask_byte >= 192 && mask_byte < 224 && (n - curr_pos >= 2))
    {
        int i = curr_pos + 1;
        for (int j = 0; j < 1; j++, i++)
        {
            if ((bytes_arr[i] & 192) != 128) return -1;
        }
        return 2;
    };
    if (mask_byte >= 224 && mask_byte < 240 && (n - curr_pos >= 3))
    {
        int i = curr_pos + 1;
        for (int j = 0; j < 2; j++, i++)
        {
            if ((bytes_arr[i] & 192) != 128) return -1;
        }
        return 3;
    };
    if (mask_byte >= 240 && mask_byte <= 247 && (n - curr_pos >= 4))
    {
        int i = curr_pos + 1;
        for (int j = 0; j < 3; j++, i++)
        {
            if ((bytes_arr[i] & 192) != 128) return -1;
        }
        return 4;
    }
    return -1;
}

void print_bytes(int n)
{
    byte* arr = (byte*)&n;
    for (int i = 0; i < 4; i++)
    {
        printf("%d ", arr[i]);
    }
}

void print(byte n)
{
    for (int i = 0; i < 8; i++)
    {
        int a = (n & ((byte)1 << i)) == 0 ? 0 : 1;
        printf("%d", a);
    }
    printf("\n");
}

void read_in_num(int* num, int index, int size)
{
    if (size == 1)
    {
        *num = bytes_arr[index];
    }
    if (size == 2)
    {
        int j = 10;

        for (int i = 4; i >= 0; i--, j--)
        {
            if ((bytes_arr[index] & ((byte)1 << i)) > 0)
            {
                *num |= ((byte)1 << j);
            }
        }

        index++;
        for (int i = 5; i >= 0; i--, j--)
        {
            if ((bytes_arr[index] & ((byte)1 << i)) > 0)
            {
                *num |= ((byte)1 << j);
            }
        }

    }
    if (size == 3)
    {
        int j = 15;

        for (int i = 3; i >= 0; i--, j--)
        {
            if ((bytes_arr[index] & ((byte)1 << i)) > 0)
            {
                *num |= ((byte)1 << j);
            }
        }

        index++;
        for (int i = 5; i >= 0; i--, j--)
        {
            if ((bytes_arr[index] & ((byte)1 << i)) > 0)
            {
                *num |= ((byte)1 << j);
            }
        }
        index++;
        for (int i = 5; i >= 0; i--, j--)
        {
            if ((bytes_arr[index] & ((byte)1 << i)) > 0)
            {
                *num |= ((byte)1 << j);
            }
        }
    }
    if (size == 4)
    {
        int j = 20;

        for (int i = 2; i >= 0; i--, j--)
        {
            if ((bytes_arr[index] & ((byte)1 << i)) > 0)
            {
                *num |= ((byte)1 << j);
            }
        }
        index++;
        for (int i = 5; i >= 0; i--, j--)
        {
            if ((bytes_arr[index] & ((byte)1 << i)) > 0)
            {
                *num |= ((byte)1 << j);
            }
        }
        index++;
        for (int i = 5; i >= 0; i--, j--)
        {
            if ((bytes_arr[index] & ((byte)1 << i)) > 0)
            {
                *num |= ((byte)1 << j);
            }
        }
        index++;
        for (int i = 5; i >= 0; i--, j--)
        {
            if ((bytes_arr[index] & ((byte)1 << i)) > 0)
            {
                *num |= ((byte)1 << j);
            }
        }
    }
}

void check_soft(int* num, int size)
{
    // 0x10ffff = 1114111
    // 0xfffd   = 65533 
    // 0xd800   = 55296
    // 0xdfff   = 57343
    if (*num > 1114111)
    {
        *num = 65533;
        return;
    }

    if (*num >= 55296 && *num <= 57343)
    {
        *num = 65533;
        return;
    }

    int number_of_bits = count_of_bits(*num);
    switch (size)
    {
    case 2:
    {
        if ((*num & 1920) == 0)
        {
            *num = 65533;
            return;
        }
        break;
    }
    case 3:
    {
        if ((*num & 63488) == 0)
        {
            *num = 65533;
            return;
        }
        break;
    }
    case 4:
    {
        if ((*num & 2031616) == 0)
        {
            *num = 65533;
            return;
        }
        break;
    }
    default: break;
    }

    return;
}

int count_of_bits(int num)
{
    int c = 0;
    while (num > 0)
    {
        c++;
        num /= 2;
    }
    return c;
}

int main()
{
    freopen("input.txt", "rb", stdin);
    freopen("output.txt", "wb", stdout);
    n = 0;
    for (; fread(&bytes_arr[n], sizeof(byte), 1, stdin); n++);

    for (int i = 0; i < n;)
    {
        int c = is_first(i);
        if (c != -1)
        {
            int num = 0;
            read_in_num(&num, i, c);
            check_soft(&num, c);
            fwrite(&num, sizeof(int), 1, stdout);
            i += c;
        }
        else
        {
            return 0;
        }
    }

    return 0;
}
