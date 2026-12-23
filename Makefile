CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -Iinclude -g
LDFLAGS = -lm
SRC = src/matrix.c src/activation.c src/layer.c src/loss.c src/network.c src/mnist.c

main: src/main.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_matrix: tests/test_matrix.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_activation: tests/test_activation.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_layer: tests/test_layer.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_mnist : tests/test_mnist.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f test_matrix test_activation test_layer test_mnist main