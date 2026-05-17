CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -O2
TARGET  = numtool
SRCS    = main.c parser.c math_utils.c
OBJS    = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c parser.h
	$(CC) $(CFLAGS) -c main.c

parser.o: parser.c parser.h math_utils.h
	$(CC) $(CFLAGS) -c parser.c

math_utils.o: math_utils.c math_utils.h
	$(CC) $(CFLAGS) -c math_utils.c

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
