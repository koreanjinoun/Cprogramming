#ifndef _MYLIB_H_
#define _MYLIB_H_

#define NUM 3

typedef struct {
    char name[20];
    int score;
} Member;

void get_data(Member list[], int size);
Member get_first(Member list[], int size);

#endif
