CC=gcc


CFLAGS=-std=c11 -Wall -Wextra -g -fopenmp


TARGET=ecosystem

SOURCES=$(wildcard *.c)

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)