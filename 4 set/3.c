#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

char* concat(char* pref, char* suff)
{
	int len = strlen(suff);
	int i = 0;
	for (; i < len; i++)
	{
		pref[i] = suff[i];
	}
	pref[i] = '\0';
	return &pref[i];
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	char str[100001];
	char suff[256];

	int n, c;
	scanf("%d", &n);

	char* s_ptr = &str[0];
	for (int i = 0; i < n; i++)
	{
		scanf("%s", suff);
		s_ptr = concat(s_ptr, suff);
	}

	frintf("%s", str);
}