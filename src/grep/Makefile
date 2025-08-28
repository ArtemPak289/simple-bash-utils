CC=gcc
CFLAGS=-Wall -Wextra -Werror -pedantic -std=c11 

s21_grep: s21_grep.c ../common/common.c
	$(CC) $(CFLAGS) s21_grep.c ../common/common.c -o s21_grep

clean:
	rm -f s21_grep