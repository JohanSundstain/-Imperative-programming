#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>

int64_t cmp(const void* num1, const void* num2)
{
	return *(int64_t*)num1 - *(int64_t*)num2;
}

int skip_same(int64_t* arr, int idx, int n)
{
	int64_t tmp = arr[idx];
	while (tmp == arr[idx] && idx < n) idx++;
	return --idx;
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n;
	scanf("%d", &n);
	int64_t* top = (int64_t*)malloc(sizeof(int64_t) * n);
	for (int i = 0; i < n; i++)
	{
		scanf("%lld", &top[i]);
	}

	int m;
	scanf("%d", &m);
	int64_t* bottom = (int64_t*)malloc(sizeof(int64_t) * m);

	int64_t* res = (int64_t)malloc(sizeof(int64_t) * (n + m));


	for (int i = 0; i < m; i++)
	{
		scanf("%lld", &bottom[i]);
	}

	qsort(top, n, sizeof(int64_t), cmp);
	qsort(bottom, m, sizeof(int64_t), cmp);

	/*for (int i = 0; i < n; i++)
	{
		printf("%lld ", top[i]);
	}
	printf("\n");
	for (int i = 0; i < m; i++)
	{
		printf("%lld ", bottom[i]);
	}*/

	int64_t* res_buff = (int64_t*)malloc(sizeof(int64_t) * (max(n, m)));

	int idx = 0;
	int j = 0;
	int i = 0;
	for (; j < n; j++)
	{
		j = skip_same(top, j, n);
		i = skip_same(bottom, i, m);

		while (bottom[i] < top[j] && i < m) i++;
		i = skip_same(bottom, i, m);

		if (bottom[i] == top[j] && i < m)
		{
			i++;
			continue;
		}

		if (i == m - 1 && top[j] > bottom[i])
		{
			j = skip_same(top, j, n);
			res_buff[idx++] = top[j];
		}

		if (top[j] < bottom[i])
		{
			res_buff[idx++] = top[j];
		}

	}

	for (int i = j; i < n; i++)
	{
		if (res_buff[idx - 1] != top[i])
		{
			res_buff[idx++] = top[i];
		}
	}

	printf("%d\n", idx);
	for (int i = 0; i < idx; i++)
	{
		printf("%lld ", res_buff[i]);

	}
	free(top);
	free(bottom);
	free(res);

	return 0;
}