CC=clang
CFLAGS=-Werror -Wall -Wextra -Wconversion -Wdouble-promotion -Wstrict-prototypes -pedantic
OBJS=graph.o path.o stack.o tsp.o
HEAD=graph.h path.h stack.h
all: tsp stack_test
.PHONY: clean format scan-build


tsp: tsp.o stack.o path.o graph.o 
	$(CC) -o $(EXEC) $(OBJS)

stack_test: stack_test.o stack.o
	$(CC) -o $@ $^

%.o: %.c graph.h path.h stack.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(EXEC) *.o

scan-build: clean
	scan-build --use-cc=clang make

format:
	clang-format -i -style=file *.[ch]

