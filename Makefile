CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -Iinclude -g
LDFLAGS = -lm
SRC = src/matrix.c src/activation.c src/layer.c

test: test_matrix test_activation
	./test_matrix
	./test_activation

test_matrix: tests/test_matrix.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_activation: tests/test_activation.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_layer: tests/test_layer.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f test_matrix test_activation test_layer

.PHONY: test clean