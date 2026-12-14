CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -Iinclude -g
LDFLAGS = -lm
TESTS = tests/test_matrix.c
SRC = src/matrix.c

test: $(SRC) $(TESTS)
	$(CC) $(CFLAGS) $^ -o test_matrix $(LDFLAGS)
	./test_matrix

clean:
	rm -f *.o test_matrix
