CC = gcc
CFLAGS = -Wall -Wextra

all: distributeur

distributeur: main.c caisse.c boissons.c interface.c stats.c caisse.h boissons.h interface.h stats.h
	$(CC) $(CFLAGS) main.c caisse.c boissons.c interface.c stats.c -o distributeur
