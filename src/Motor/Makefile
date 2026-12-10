CC = gcc
include yah.mk
CFLAGS = -Wall -Wextra -std=c11
TARGET = pruebaMotor.exe
.PHONY: all test clean
all: $(TARGET)
$(TARGET): pruebaMotor.c motorJuego.c motorJuego.h $(YAH_CORE) $(YAH_HEADERS)
	$(CC) $(CFLAGS) $(YAH_CPPFLAGS) pruebaMotor.c motorJuego.c $(YAH_CORE) -o $@ -lm
test: $(TARGET)
	./$(TARGET)
clean:
	rm -f $(TARGET)
