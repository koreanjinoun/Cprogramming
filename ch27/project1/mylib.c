#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "mylib.h"
int data_input()
{
	int a;
	printf("정수를 입력하세요\n");
	scanf("%d", &a);
	return a;
}
int compare(int a, int b)
{
	if (a >= b) {
		return a;
	}
	else {
		return b;
	}
}
void data_print(int sum)
{
	printf("큰 수는 %d입니다\n", sum);
}
