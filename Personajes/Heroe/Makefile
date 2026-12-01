
CC = gcc
CFLAGS = -Wall -std=c11

LIBS = -lfreeglut -lopengl32 -lglu32 -lm

TARGET = Heroe.exe

SRCS = main.c arqueologo.c

.PHONY: all run clean

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
