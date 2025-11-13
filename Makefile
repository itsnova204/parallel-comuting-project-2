CC=gcc
CFLAGS=-Iinclude -std=c11 -Wall -Wextra -g -fopenmp


TARGET=ecosystem

SOURCES=$(wildcard src/*.c)
OBJECTS=$(patsubst src/%.c, %.o, $(SOURCES))


all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

run: all
	./$(TARGET) #< data/example.in

%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)