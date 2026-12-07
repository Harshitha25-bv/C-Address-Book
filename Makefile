CC = gcc
CFLAGS = -Wall -Wextra
TARGET = addressbook

SOURCES = main.c contact.c file.c

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
