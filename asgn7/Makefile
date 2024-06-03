CC=clang
CFLAGS=-Werror -Wall -Wextra -Wconversion -Wdouble-promotion -Wstrict-prototypes -pedantic
OBJS=graph.o path.o stack.o tsp.o
HEAD=graph.h path.h stack.h
EXEC=tsp
EXEC_STACK_TEST=stack_test
all: tsp stack_test
.PHONY: clean format scan-build

all: $(EXEC) $(EXEC_STACK_TEST)

$(EXEC): tsp.o stack.o path.o graph.o 
	$(CC) -o $(EXEC) $(OBJS)

$(EXEC_STACK_TEST): stack_test.o stack.o
	$(CC) -o $@ $^

%.o: %.c graph.h path.h stack.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(EXEC) *.o

scan-build: clean
	scan-build --use-cc=clang make

format:
	clang-format -i -style=file *.[ch]

