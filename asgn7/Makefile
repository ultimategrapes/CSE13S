CC=clang
CFLAGS=-Werror -Wall -Wextra -Wconversion -Wdouble-promotion -Wstrict-prototypes -pedantic
HEAD=graph.h path.h stack.h
all: tsp stack_test

tsp: tsp.o stack.o path.o graph.o 
	$(CC) $^ $(LFLAGS) -o $@

stack_test: stack_test.o stack.o
	$(CC) $^ $(LFLAGS) -o $@

%.o: %.c graph.h path.h stack.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(EXEC) *.o

scan-build: clean
	scan-build --use-cc=clang make

clean:
	rm -rf tsp *.o

format:
	clang-format -i -style=file *.[ch]
.PHONY: all clean format
