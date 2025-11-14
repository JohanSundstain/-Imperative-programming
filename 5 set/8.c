#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#define MAX 2000
#define TO_INT(a) ((int)((a)-48))
#define TO_CHAR(a) ((char)((a)+48))

typedef struct {
	int len;
	char arr[MAX];
} LongInt;

static LongInt stack[MAX];
static int st_ptr = 0;

void print()
{
	int i = stack[st_ptr].len - 1;

	for (; i >= 0; i--)
	{
		printf("%c", stack[st_ptr].arr[i]);
	}
	printf("\n");
}

void reverse()
{
	LongInt a;
	a.len = 0;
	for (int i = stack[st_ptr].len - 1; i >= 0; i--)
	{
		a.arr[a.len++] = stack[st_ptr].arr[i];
	}
	a.arr[a.len] = '\0';
	stack[st_ptr] = a;
}

int is_sign(char c)
{
	if (c == '-') return 1;
	return 0;
}

void push()
{
	stack[st_ptr].len = 0;
	int c;
	while ((c = getchar()) != '\n' && c != EOF)
	{
		stack[st_ptr].arr[stack[st_ptr].len++] = c;
	}
	stack[st_ptr].arr[stack[st_ptr].len] = '\0';
	reverse();
	print();
	st_ptr++;
}

int compare_num(int ptr_a, int ptr_b, int sign_a, int sign_b)
{
	if (stack[ptr_a].len > stack[ptr_b].len) return 1;
	else if (stack[ptr_a].len < stack[ptr_b].len) return -1;
	else
	{
		for (int i = stack[ptr_a].len - 1; i >= 0; i--)
		{
			if (stack[ptr_a].arr[i] > stack[ptr_b].arr[i]) return 1;
			if (stack[ptr_a].arr[i] < stack[ptr_b].arr[i]) return -1;
		}
	}
	return 0;
}

void mult(int ptr_a, int ptr_b, int sign)
{
	LongInt* a = &stack[ptr_a];
	LongInt* b = &stack[ptr_b];
	stack[st_ptr].len = 0;

	for (int i = 0; i < MAX; i++)
	{
		stack[st_ptr].arr[i] = '\0';
	}

	int tmp = 0;
	int index_in_res = 0;
	for (register int i = 0; i < a->len; i++) // Цикл по числу а
	{
		index_in_res = i; // Индекс в массиве, куда записывается результат
		for (register int j = 0; j < b->len; j++) // Цикл по числу b
		{
			int from_res = stack[st_ptr].arr[index_in_res] == '\0' ? 0 : TO_INT(stack[st_ptr].arr[index_in_res]);
			tmp = (TO_INT(b->arr[j]) * TO_INT(a->arr[i])) + tmp + from_res;
			stack[st_ptr].arr[index_in_res++] = TO_CHAR(tmp % 10);
			tmp /= 10;
		}
		while (tmp > 0)
		{
			stack[st_ptr].arr[index_in_res++] = TO_CHAR(tmp % 10);
			tmp /= 10;
		}

	}

	stack[st_ptr].len = index_in_res;
	if (sign) stack[st_ptr].arr[stack[st_ptr].len++] = '-';
	stack[st_ptr] = stack[st_ptr];
	print();
	st_ptr++;
}

void add(int ptr_a, int ptr_b, int sign)
{
	LongInt* a = stack[ptr_a].len > stack[ptr_b].len ? &stack[ptr_a] : &stack[ptr_b];
	LongInt* b = stack[ptr_b].len < stack[ptr_a].len ? &stack[ptr_b] : &stack[ptr_a];
	stack[st_ptr].len = 0;

	for (int i = 0; i < MAX; i++)
	{
		stack[st_ptr].arr[i] = '\0';
	}

	int tmp = 0;
	unsigned i;
	for (i = 0; i < b->len; i++)
	{
		tmp = TO_INT(a->arr[i]) + TO_INT(b->arr[i]) + tmp;
		stack[st_ptr].arr[i] = TO_CHAR(tmp % 10);
		stack[st_ptr].len++;
		tmp /= 10;
	}
	for (; i < a->len; i++)
	{
		tmp = TO_INT(a->arr[i]) + tmp;
		stack[st_ptr].arr[i] = TO_CHAR(tmp % 10);
		stack[st_ptr].len++;
		tmp /= 10;
	}
	if (tmp > 0)
	{
		stack[st_ptr].arr[i] = TO_CHAR(tmp % 10);
		stack[st_ptr].len++;
	}

	if (sign == 1) stack[st_ptr].arr[stack[st_ptr].len++] = '-';
	stack[st_ptr] = stack[st_ptr];
	print();
	st_ptr++;
}

void sub(int ptr_a, int ptr_b, int sign)
{
	LongInt* a = &stack[ptr_a];
	LongInt* b = &stack[ptr_b];
	stack[st_ptr].len = 0;

	for (int i = 0; i < MAX; i++)
	{
		stack[st_ptr].arr[i] = '\0';
	}

	int tmp = 0;
	unsigned i;
	for (i = 0; i < b->len; i++)
	{
		tmp = TO_INT(a->arr[i]) - TO_INT(b->arr[i]) - tmp;
		if (tmp < 0)
		{
			stack[st_ptr].arr[i] = TO_CHAR(tmp + 10);
			tmp = 1;
		}
		else
		{
			stack[st_ptr].arr[i] = TO_CHAR(tmp);
			tmp = 0;
		}
		stack[st_ptr].len++;
	}

	for (; i < a->len; i++)
	{
		tmp = TO_INT(a->arr[i]) - tmp;
		if (tmp < 0)
		{
			stack[st_ptr].arr[i] = TO_CHAR(tmp + 10);
			tmp = 1;
		}
		else
		{
			stack[st_ptr].arr[i] = TO_CHAR(tmp);
			tmp = 0;
		}
		stack[st_ptr].len++;
	}

	while (stack[st_ptr].arr[stack[st_ptr].len - 1] == '0')
	{
		stack[st_ptr].len--;
	}

	if (stack[st_ptr].arr[stack[st_ptr].len - 1] == '0') stack[st_ptr].len--;

	if (sign == 1) stack[st_ptr].arr[stack[st_ptr].len++] = '-';
	stack[st_ptr] = stack[st_ptr];
	print();
	st_ptr++;

}

void do_comm(int comm, int first, int last)
{
	//———————————NO SWITCHES ? ———————————
	//⠀⣞⢽⢪⢣⢣⢣⢫⡺⡵⣝⡮⣗⢷⢽⢽⢽⣮⡷⡽⣜⣜⢮⢺⣜⢷⢽⢝⡽⣝
	//⠸⡸⠜⠕⠕⠁⢁⢇⢏⢽⢺⣪⡳⡝⣎⣏⢯⢞⡿⣟⣷⣳⢯⡷⣽⢽⢯⣳⣫⠇
	//⠀⠀⢀⢀⢄⢬⢪⡪⡎⣆⡈⠚⠜⠕⠇⠗⠝⢕⢯⢫⣞⣯⣿⣻⡽⣏⢗⣗⠏⠀
	//⠀⠪⡪⡪⣪⢪⢺⢸⢢⢓⢆⢤⢀⠀⠀⠀⠀⠈⢊⢞⡾⣿⡯⣏⢮⠷⠁⠀⠀
	//⠀⠀⠀⠈⠊⠆⡃⠕⢕⢇⢇⢇⢇⢇⢏⢎⢎⢆⢄⠀⢑⣽⣿⢝⠲⠉⠀⠀⠀⠀
	//⠀⠀⠀⠀⠀⡿⠂⠠⠀⡇⢇⠕⢈⣀⠀⠁⠡⠣⡣⡫⣂⣿⠯⢪⠰⠂⠀⠀⠀⠀
	//⠀⠀⠀⠀⡦⡙⡂⢀⢤⢣⠣⡈⣾⡃⠠⠄⠀⡄⢱⣌⣶⢏⢊⠂⠀⠀⠀⠀⠀⠀
	//⠀⠀⠀⠀⢝⡲⣜⡮⡏⢎⢌⢂⠙⠢⠐⢀⢘⢵⣽⣿⡿⠁⠁⠀⠀⠀⠀⠀⠀⠀
	//⠀⠀⠀⠀⠨⣺⡺⡕⡕⡱⡑⡆⡕⡅⡕⡜⡼⢽⡻⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
	//⠀⠀⠀⠀⣼⣳⣫⣾⣵⣗⡵⡱⡡⢣⢑⢕⢜⢕⡝⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
	//⠀⠀⠀⣴⣿⣾⣿⣿⣿⡿⡽⡑⢌⠪⡢⡣⣣⡟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
	//⠀⠀⠀⡟⡾⣿⢿⢿⢵⣽⣾⣼⣘⢸⢸⣞⡟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
	//⠀⠀⠀⠀⠁⠇⠡⠩⡫⢿⣝⡻⡮⣒⢽⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
	//—————————————————————————————
	LongInt* fir_n = &stack[first];
	LongInt* sec_n = &stack[last];

	int sign_a = 0, sign_b = 0;
	if (is_sign(fir_n->arr[fir_n->len - 1]))
	{
		fir_n->len--;
		sign_a = 1;
	}
	if (is_sign(sec_n->arr[sec_n->len - 1]))
	{
		sec_n->len--;
		sign_b = 1;
	}

	int cmp = compare_num(first, last, sign_a, sign_b);

	if (comm == 1)
	{
		if (first == last)
		{
			add(first, last, sign_a);
		}
		else if (sign_a == sign_b)
		{
			if (cmp == 1)
			{
				add(first, last, sign_a);
			}
			else
			{
				add(last, first, sign_a);
			}
		}
		else
		{
			if (cmp == 0)
			{
				stack[st_ptr].arr[0] = '0';
				stack[st_ptr].len = 1;
				print();
				st_ptr++;
			}
			else
			{
				if (cmp == 1)
				{
					sub(first, last, sign_a);
				}
				else
				{
					sub(last, first, sign_b);
				}

			}
		}
	}
	if (comm == 2)
	{
		if (first == last)
		{
			if (sign_a) fir_n->len++;
			stack[st_ptr].arr[0] = '0';
			stack[st_ptr].len = 1;
			print();
			st_ptr++;
			return;
		}
		if (sign_a == sign_b)
		{
			if (cmp == 0)
			{
				stack[st_ptr].arr[0] = '0';
				stack[st_ptr].len = 1;
				print();
				st_ptr++;
			}
			else
			{
				if (sign_a == 0)
				{
					if (cmp == 1)
					{
						sub(first, last, 0);
					}
					else
					{
						sub(last, first, 1);
					}
				}
				else
				{
					if (cmp == 1)
					{
						sub(first, last, 1);
					}
					else
					{
						sub(last, first, 0);
					}
				}

			}
		}
		else if (sign_a > sign_b)
		{
			add(first, last, 1);
		}
		else
		{
			add(first, last, 0);
		}
	}
	if (comm == 3)
	{
		if ((fir_n->len == 1 && fir_n->arr[0] == '0') ||
			(sec_n->len == 1 && sec_n->arr[0] == '0'))
		{
			stack[st_ptr].arr[0] = '0';
			stack[st_ptr].len = 1;
			print();
			st_ptr++;
		}
		else
		{
			if (last == first)
			{
				mult(first, last, 0);
			}
			else
			{
				mult(first, last, (sign_a && !sign_b) || (!sign_a && sign_b));
			}

		}
	}

	if (sign_a) fir_n->len++;
	if (sign_b) sec_n->len++;
}

int main()
{
	freopen("input.txt", "r", stdin);
	freopen("output.txt", "w", stdout);

	int n;
	int comm, ind_n, ind_m;

	scanf("%d\n", &n);

	for (int i = 0; i < n; i++)
	{
		scanf("%d ", &comm);

		switch (comm)
		{
		case 0: push(); break;
		default: scanf("%d %d\n", &ind_n, &ind_m); do_comm(comm, ind_n, ind_m); break;
		}
	}

	return 0;
}