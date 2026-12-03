#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#include <stdio.h>
#include <string.h>
#include "mylib.h"

void get_data(Member list[], int size)
{
    for (int i = 0; i < size; i++) {
        printf("이름을 입력하시오: ");
        scanf("%s", list[i].name);
        printf("성적을 입력하시오: ");
        scanf("%d", &list[i].score);
    }
}

Member get_first(Member list[], int size)
{
    Member* p = &list[0];

    for (int i = 1; i < size; i++) {
        if (strcmp(p->name, list[i].name) > 0) {
            p = &list[i];
        }
    }

    return *p;
}
