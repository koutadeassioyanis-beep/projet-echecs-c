CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = echecs
SRCS = main.c plateau.c regles.c sauvegarde.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c echecs.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
