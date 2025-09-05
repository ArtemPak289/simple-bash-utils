#include "s21_cat.h"

#include "../common/common.h"

int main(int argc, char *argv[]) {
  if (argc < 2) {
    print_error("n/a");
    return 1;
  }

  cat_flags flags = {false, false, false, false, false};

  int index = 1;
  parse(argc, argv, &flags, &index);

  if (index >= argc) {
    print_error("n/a");
    return 1;
  }

  for (int i = index; i < argc; i++) {
    cat(argv[i], flags);
  }

  return 0;
}

// parsing func
void parse(int argc, char *argv[], cat_flags *flags, int *index) {
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      if (strcmp(argv[i], "--number-nonblank") == 0) {
        flags->b = true;
      } else if (strcmp(argv[i], "--number") == 0) {
        flags->n = true;
      } else if (strcmp(argv[i], "--squeeze-blank") == 0) {
        flags->s = true;
      } else if (strcmp(argv[i], "--show-ends") == 0) {
        flags->e = true;
      } else if (strcmp(argv[i], "--show-tabs") == 0) {
        flags->t = true;
      } else {
        for (int j = 1; argv[i][j] != '\0'; j++) {
          switch (argv[i][j]) {
            case 'b':
              flags->b = true;
              break;
            case 'e':
              flags->e = true;
              break;
            case 'n':
              flags->n = true;
              break;
            case 's':
              flags->s = true;
              break;
            case 't':
              flags->t = true;
              break;
            case 'E':
              flags->e = true;
              break;
            case 'T':
              flags->t = true;
              break;
          }
        }
      }
    } else {
      *index = i;
      break;
    }
  }
}

void cat(const char *filename, cat_flags flags) {
  FILE *fp = fopen(filename, "r");
  if (!fp) {
    print_error("n/a");
    return;
  }

  int c, prev = '\n';
  int line_num = 1;
  int count = 0;
  bool squeeze = false;

  while ((c = fgetc(fp)) != EOF) {
    if (flags.s && c == '\n' && prev == '\n') {
      count++;
      if (count > 1) {
        squeeze = true;
        continue;
      }
    } else {
      count = 0;
      squeeze = false;
    }

    if (prev == '\n' && !squeeze) {
      if (flags.b && c != '\n') {
        printf("%6d\t", line_num++);
      } else if (flags.n && !flags.b) {
        printf("%6d\t", line_num++);
      }
    }

    if (flags.t && c == '\t') {
      printf("^I");
    } else if (flags.e && c == '\n') {
      printf("$\n");
    } else {
      putchar(c);
    }
    prev = c;
  }

  fclose(fp);
}
