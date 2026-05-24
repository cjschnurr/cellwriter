all: test.o
	gcc `pkg-config --libs glib-2.0 gtk+-2.0` -ggdb -lXtst test.o -o test

test_history: test_history.o ../src/history.o
	gcc `pkg-config --libs glib-2.0` -ggdb test_history.o ../src/history.o -o test_history

clean:
	-rm -f test test.o test_history test_history.o

test.o: test.c
	gcc `pkg-config --cflags glib-2.0 gtk+-2.0` -ggdb -Wall -c test.c

test_history.o: test_history.c
	gcc `pkg-config --cflags glib-2.0` -ggdb -Wall -c test_history.c
