#ifndef S21_GREP_H
#define S21_GREP_H
#define SIZE 4096

#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  bool i, v, c, n, l, h, s, f, o;
  char pattern[SIZE];
} grep_flags;

void parse(int argc, char *argv[], grep_flags *flags, int *file_index);
void grep(const char *filename, grep_flags flags, int multiple_files);
void flagO(const char *line, regex_t *regex, int line_num, const char *filename,
           grep_flags flags, int multiple_files);

#endif
