// **********************************************
// 제 목 : 실습과제27.3
// 날 짜 : 2026년 12월 3일
// 작성자 : 2600057 김진언
// **********************************************

#include <stdio.h>
#include "mylib.h"

int main(void)
{
    Member list[NUM];
    Member first;

    get_data(list, NUM);
    first = get_first(list, NUM);

    printf("제일 앞에 나오는 이름은 %s, 점수는 %d점\n", first.name, first.score);

    return 0;
}
