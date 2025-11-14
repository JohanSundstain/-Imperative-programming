#include <stdio.h>
#include <stdlib.h>

struct map
{
    int key;
    int value;
};

void qsort_my(struct map* arr, int n)
{
    int i = 0;
    int j = n - 1;

    int mid = arr[n / 2].key;

    do
    {
        while (arr[i].key < mid)
        {
            i++;
        }
        while (arr[j].key > mid)
        {
            j--;
        }

        if (i <= j) {
            struct map tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    } while (i <= j);

    if (j > 0) {
        qsort_my(arr, j + 1);
    }
    if (i < n) {
        qsort_my(&arr[i], n - i);
    }
}

struct map* append(struct map* prev, int key, int n)
{
    if (prev == NULL)
    {
        prev = (struct map*)malloc(sizeof(struct map));
        prev[0].key = key;
        prev[0].value = 1;
    }
    else
    {
        prev = (struct map*)realloc(prev, sizeof(struct map) * (n + 1));
        prev[n].key = key;
        prev[n].value = 1;
    }
    return prev;
}

int is_exists(struct map* ptr_arr, int key, int n)
{
    if (ptr_arr != NULL)
    {
        for (int i = 0; i < n; i++)
        {
            if (ptr_arr[i].key == key)
            {
                ptr_arr[i].value++;
                return 1;
            }
        }
    }

    return 0;
}

struct map* find_change(struct map* ptr_arr, int key, int* n)
{
    if (is_exists(ptr_arr, key, *n))
    {

    }
    else
    {
        ptr_arr = append(ptr_arr, key, *n);
        (*n)++;  // If we meet unique num count ++
    }
    return ptr_arr;
}

int main()
{
    FILE* out = fopen("output.txt", "w");
    FILE* in = fopen("input.txt", "r");

    int n, count = 0;
    struct map* my_map = NULL;

    fscanf(in, "%d\n", &n);

    int number;
    for (int i = 0; i < n; i++)
    {
        fscanf(in, "%d ", &number);
        my_map = find_change(my_map, number, &count);
    }

    qsort_my(my_map, count);

    for (int i = 0; i < count; i++)
    {
        fprintf(out, "%d: %d\n", my_map[i].key, my_map[i].value);
    }

    return 0;
}