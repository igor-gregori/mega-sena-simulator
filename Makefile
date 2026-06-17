CC = gcc
CFLAGS = -O2 -Wall -Wextra -march=native
SRC = src/main.c src/sorteio.c src/aposta.c src/apuracao.c
TARGET = megasena

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(TARGET)

.PHONY: clean
