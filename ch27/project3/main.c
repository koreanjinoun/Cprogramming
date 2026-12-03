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
