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
double data_math(int x)
{
	return 1.5 * x * x * x - 3 * x + 0.7;
}
void data_print(double x)
{
	printf("결과 값은 %g입니다\n", x);
}
