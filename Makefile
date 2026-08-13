CC = gcc

CFLAGS = -Wall -Wextra -g

SRC = main.c compiler.c memory.c processor.c

OBJ = $(SRC:.c=.o)

TARGET = simulator

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

rebuild: clean all

run:
	./$(TARGET) program.txt program.byte data.byte