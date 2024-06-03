CC=clang
CFLAGS=-Werror -Wall -Wextra -Wconversion -Wdouble-promotion -Wstrict-prototypes -pedantic
OBJS=graph.o path.o stack.o tsp.o
HEAD=graph.h path.h stack.h
EXEC=tsp
EXEC_STACK_TEST=stack_test

.PHONY: clean format scan-build

all: $(EXEC) $(EXEC_STACK_TEST)

$(EXEC): $(OBJS)
	$(CC) -o $(EXEC) $(OBJS)

$(EXEC_STACK_TEST): stack_test.o stack.o
	$(CC) -o $@ $^

%.o: %.c graph.h path.h stack.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(EXEC) $(EXEC_STACK_TEST) $(OBJS) *.o

scan-build: clean
	scan-build --use-cc=clang make

format:
	clang-format -i -style=file *.[ch]


