CC = g++

CFLAGS = -c -Wall

all: matrix_ops

matrix_ops: matrix_ops.o
	$(CC) matrix_ops.o -o matrix_ops

matrix_ops.o: matrix_ops.cpp
	$(CC) $(CFLAGS) matrix_ops.cpp

clean:
	rm -rf *.o matrix_ops