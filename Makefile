CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g

all:
	$(CC) $(CFLAGS) main.c ./src/parser.c -o log_parser

clean:
	rm -f log_parser
