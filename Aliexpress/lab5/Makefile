CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = app
OBJS = main.o products.o input.o file.o

all: $(TARGET)

$(TARGET): $(OBJS) #app: main.o products.o input.o file.o
	 $(CC) $^ -o $@ # gcc main.o products.o input.o file.o -o app

main.o: main.c products.h
 	$(CC) $(CFLAGS) -c  $< -o $@ # gcc -Wall -Wextra -std=c11 -g -c main.c -o main.o

products.o: products.c products.h
 	$(CC) $(CFLAGS) -c $< -o $@

input.o: input.c products.h
 	$(CC) $(CFLAGS) -c $< -o $@

file.o: file.c products.h
 	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)