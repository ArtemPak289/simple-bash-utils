CC=gcc
CFLAGS=-Wall -Wextra -Werror -pedantic -std=c11 
SRC=s21_grep.c ../common/common.c
TARGET=s21_grep

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

rebuild: clean all

valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) ../text.txt