CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = app
OBJS = main.o products.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@

main.o: main.c products.h
	$(CC) $(CFLAGS) -c $< -o $@

products.o: products.c products.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)
