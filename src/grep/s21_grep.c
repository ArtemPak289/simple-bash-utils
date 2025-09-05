#include "s21_grep.h"

#include "../common/common.h"

int main(int argc, char *argv[]) {
  if (argc < 3) {
    print_error("n/a");
    return 1;
  }

  grep_flags flags = {false, false, false, false, false,
                      false, false, false, false, ""};
  int file_index = 0;
  parse(argc, argv, &flags, &file_index);

  if (strlen(flags.pattern) == 0) {
    print_error("n/a");
    return 1;
  }

  int num_files = argc - file_index;

  if (file_index >= argc) {
    grep("-", flags, false);
  } else {
    for (int i = file_index; i < argc; i++) {
      grep(argv[i], flags, num_files > 1);
    }
  }

  return 0;
}

void parse(int argc, char *argv[], grep_flags *flags, int *file_index) {
  *file_index = -1;
  flags->pattern[0] = '\0';
  bool pattern_set = false;
  char temp_pattern[SIZE] = {0};

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      if (strcmp(argv[i], "-e") == 0 && i + 1 < argc) {
        strncat(temp_pattern, argv[++i], SIZE - strlen(temp_pattern) - 1);
        strncat(temp_pattern, "|", SIZE - strlen(temp_pattern) - 1);
        pattern_set = true;
      } else if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
        FILE *pattern_file = fopen(argv[++i], "r");
        if (!pattern_file) {
          if (!flags->s) {
            print_error("n/a");
          }
          continue;
        }

        char buffer[SIZE];
        bool has_patterns = false;
        while (fgets(buffer, sizeof(buffer), pattern_file)) {
          size_t len = strlen(buffer);
          if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
          }
          if (strlen(buffer) > 0) {
            strncat(temp_pattern, buffer, SIZE - strlen(temp_pattern) - 1);
            strncat(temp_pattern, "|", SIZE - strlen(temp_pattern) - 1);
            has_patterns = true;
          }
        }
        fclose(pattern_file);
        if (!has_patterns && !pattern_set) {
          print_error("n/a");
        } else {
          pattern_set = true;
        }
        flags->f = true;
      } else {
        for (int j = 1; argv[i][j] != '\0'; j++) {
          switch (argv[i][j]) {
            case 'i':
              flags->i = true;
              break;
            case 'v':
              flags->v = true;
              break;
            case 'c':
              flags->c = true;
              break;
            case 'l':
              flags->l = true;
              break;
            case 'n':
              flags->n = true;
              break;
            case 'h':
              flags->h = true;
              break;
            case 's':
              flags->s = true;
              break;
            case 'f':
              flags->f = true;
              break;
            case 'o':
              flags->o = true;
              break;
          }
        }
      }
    } else if (!pattern_set) {
      strncat(temp_pattern, argv[i], SIZE - strlen(temp_pattern) - 1);
      pattern_set = true;
    } else {
      *file_index = i;
      break;
    }
  }

  size_t len = strlen(temp_pattern);
  if (len > 0 && temp_pattern[len - 1] == '|') {
    temp_pattern[len - 1] = '\0';
  }

  // Copy to flags->pattern
  if (strlen(temp_pattern) == 0 && pattern_set) {
    print_error("n/a");
  } else {
    strncpy(flags->pattern, temp_pattern, sizeof(flags->pattern) - 1);
  }

  if (*file_index == -1) {
    *file_index = argc;
  }
}

void flagO(const char *line, regex_t *regex, int line_num, const char *filename,
           grep_flags flags, int multiple_files) {
  regmatch_t match;
  const char *p = line;

  while (regexec(regex, p, 1, &match, 0) == 0) {
    if (match.rm_so == -1 || match.rm_so == match.rm_eo) break;

    if (multiple_files && !flags.h) printf("%s:", filename);
    if (flags.n) printf("%d:", line_num);
    printf("%.*s\n", (int)(match.rm_eo - match.rm_so), p + match.rm_so);

    p += match.rm_eo;
  }
}

void grep(const char *filename, grep_flags flags, int multiple_files) {
  FILE *fp;
  if (strcmp(filename, "-") == 0) {
    fp = stdin;
  } else {
    fp = fopen(filename, "r");
  }

  if (!fp) {
    if (!flags.s) {
      print_error("n/a");
    }
    return;
  }

  regex_t regex;
  int cflags = REG_EXTENDED | (flags.i ? REG_ICASE : 0);
  if (regcomp(&regex, flags.pattern, cflags) != 0) {
    print_error("n/a");
    fclose(fp);
    return;
  }

  // Check for invalid flag combination
  if (flags.o && flags.v) {
    print_error("n/a");
    regfree(&regex);
    fclose(fp);
    return;
  }

  char buffer[SIZE];
  int line_num = 0, match_count = 0;
  bool file_printed = false;

  while (fgets(buffer, sizeof(buffer), fp)) {
    line_num++;
    int matched = (regexec(&regex, buffer, 0, NULL, 0) == 0);
    if (flags.v) matched = !matched;

    if (matched) {
      match_count++;

      if (flags.l) {
        if (!file_printed) {
          printf("%s\n", filename);
          file_printed = true;
        }
        continue;  // Continue to check for more matches
      }

      if (!flags.c) {
        if (flags.o) {
          flagO(buffer, &regex, line_num, filename, flags, multiple_files);
        } else {
          if (multiple_files && !flags.h) printf("%s:", filename);
          if (flags.n) printf("%d:", line_num);
          printf("%s", buffer);
          if (buffer[strlen(buffer) - 1] != '\n') printf("\n");
        }
      }
    }
  }

  if (flags.c) {
    if (multiple_files && !flags.h && !flags.l) printf("%s:", filename);
    if (flags.l && match_count > 0) {
      printf("%s\n", filename);
    } else if (!flags.l) {
      printf("%d\n", match_count);
    }
  }

  regfree(&regex);
  if (fp != stdin) fclose(fp);
}
