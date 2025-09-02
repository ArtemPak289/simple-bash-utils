#ifndef S21_GREP_H
#define S21_GREP_H
#define SIZE 4096

#include <stdbool.h>  
#include <stdio.h>

typedef struct {
    bool i, v, c, n, l, h, s, f, o;
    char pattern[SIZE];
} grep_flags;

void parse_grep_flags(int argc, char *argv[], grep_flags *flags, int *file_index);
void grep_func();
#endif


