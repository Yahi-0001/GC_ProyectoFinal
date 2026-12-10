CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = pruebaEstructuras.exe
.PHONY: all test clean
all: $(TARGET)
$(TARGET): pruebaEstructuras.c pilaEstados.c pilaEstados.h colaCinematicas.c colaCinematicas.h
	$(CC) $(CFLAGS) pruebaEstructuras.c pilaEstados.c colaCinematicas.c -o $(TARGET) -lm
test: all
	./$(TARGET)
clean:
	rm -f $(TARGET)
