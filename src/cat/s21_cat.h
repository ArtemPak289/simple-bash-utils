#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool b, e, n, s, t;
} cat_flags;
void parse_cat_flags(int argc, char *argv[], cat_flags *flags, int *file_index);
void cat_file(const char *filename, cat_flags flags);

#endif
