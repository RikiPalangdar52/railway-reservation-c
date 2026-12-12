CC = gcc
CFLAGS = -Wall -Wextra -g
SRC = src/main.c src/train.c src/booking.c src/storage.c src/utils.c
TARGET = railway

all:
	mkdir -p data
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) data/*.dat
