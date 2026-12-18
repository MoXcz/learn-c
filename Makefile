CC = clang
CFLAGS = -g -fsanitize=undefined -fno-sanitize-recover=all -std=c23 -Wall -Wextra

launch: main.c checklist.c checklist.h
	$(CC) $(CFLAGS) -o launch main.c checklist.c
