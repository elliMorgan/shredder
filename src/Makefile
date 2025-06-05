TARGET=shredder
OBJS=main.o files.o util.o random.o
CC=gcc
BIN=~/Desktop/c/bin/$(TARGET)
CFLAGS=-Wall -I../include -Wextra -Werror -m32 -Wpedantic


all: clean $(TARGET)


$(TARGET): $(OBJS)
	gcc $(CFLAGS) -o $(TARGET) $(OBJS)
	strip --strip-all $(TARGET)
	mv $(TARGET) $(BIN)


debug: CFLAGS += -DDEBUG
debug: clean  $(TARGET)


%.o: %.c
	gcc $(CFLAGS) -c -o $@ $<


clean:
	-rm $(TARGET)
	-rm $(OBJS)
	-rm $(BIN)

