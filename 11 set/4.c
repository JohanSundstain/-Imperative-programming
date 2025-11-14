#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef int (*_CmpFunction)(const void*, const void*);
typedef unsigned char byte;

int cmpStr(const void* a, const void* b)
{
	const char** str_a = (const char**)a;
	const char** str_b = (const char**)b;
	return strcmp((*str_a), (*str_b));
}

int cmpInt(const void* a, const void* b)
{
	if (*(int64_t*)a == *(int64_t*)b)
	{
		return 0;
	}
	if (*(int64_t*)a > *(int64_t*)b)
	{
		return 1;
	}
	else
	{
		return -1;
	}
}

size_t lower_bound(const void* _Array, size_t _NumOfElements, size_t _SizeOfElements,
	const void* _Element, _CmpFunction func)
{
	int32_t leftBound = 0;
	int32_t rightBound = _NumOfElements;

	while (leftBound < rightBound)
	{
		int32_t middle = leftBound + (rightBound - leftBound) / 2;
		const void* pointer = (byte*)_Array + (_SizeOfElements * middle);
		int resultCmp = func(pointer, _Element);

		if (resultCmp == 0 || resultCmp > 0)
		{
			rightBound = middle;
		}
		else
		{
			leftBound = middle + 1;
		}
	}

	return (size_t)leftBound;
}

int main() {
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int sizeIntArray;
	scanf("%d", &sizeIntArray);
	int64_t* arrayInt = (int64_t*)malloc(sizeof(int64_t) * sizeIntArray);

	for (int i = 0; i < sizeIntArray; i++)
	{
		scanf("%lld", &arrayInt[i]);
	}

	int sizeStringArray;
	scanf("%d", &sizeStringArray);
	char** arrayString = (char**)malloc(sizeof(char*) * sizeStringArray);

	for (int i = 0; i < sizeStringArray; i++)
	{
		arrayString[i] = (char*)malloc(sizeof(char) * 32);
		scanf("%s", arrayString[i]);
	}

	qsort(arrayInt, sizeIntArray, sizeof(int64_t), cmpInt);
	qsort(arrayString, sizeStringArray, sizeof(char*), cmpStr);

	int numberOfTestsInt;
	scanf("%d\n", &numberOfTestsInt);
	for (int i = 0; i < numberOfTestsInt; i++)
	{
		int64_t num;
		scanf("%lld\n", &num);
		printf("%u\n", lower_bound(arrayInt, sizeIntArray, sizeof(int64_t), &num, cmpInt));
	}

	int numberOfTestsString;
	char* buffStr = (char*)malloc(sizeof(char) * 32);
	scanf("%d\n", &numberOfTestsString);
	for (int i = 0; i < numberOfTestsString; i++)
	{
		scanf("%s", buffStr);
		printf("%u\n", lower_bound(arrayString, sizeStringArray, sizeof(char*), &buffStr, cmpStr));
	}

	free(arrayInt);
	for (int i = 0; i < sizeStringArray; i++)
	{
		free(arrayString[i]);
	}
	free(arrayString);
	free(buffStr);
	return 0;
}