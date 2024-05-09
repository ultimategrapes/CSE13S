CC=clang
CFLAGS=-Wall -Wextra -Wstrict-prototypes -Werror -pedantic
EXECS= xd bad_xd

# Ensure that executable supports debugging.
CFLAGS+=-gdwarf-4

.PHONY: all
all: $(EXECS)

.PHONY: format
format: 
	clang-format -i -style=file *.[ch]

.PHONY: clean
clean:
	rm -f $(EXECS) *.o

