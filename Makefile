CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = gerador

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o

.PHONY: all clean
