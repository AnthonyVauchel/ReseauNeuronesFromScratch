CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -Iinclude -g
LDFLAGS = -lm
SRC = src/matrix.c src/activation.c

test: test_matrix test_activation
	./test_matrix
	./test_activation

test_matrix: tests/test_matrix.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_activation: tests/test_activation.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f test_matrix test_activation

.PHONY: test clean