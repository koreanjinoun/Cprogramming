// **********************************************
// 제 목 : 실습과제27.1
// 날 짜 : 2026년 12월 3일
// 작성자 : 2600057 김진언
// **********************************************


#include "mylib.h"
int main()
{
	int a, b, sum;
	a = data_input();
	b = data_input();
	sum = compare(a, b);
	data_print(sum);
	return 0;
}
