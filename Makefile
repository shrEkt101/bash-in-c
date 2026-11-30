CFLAGS ?= -g -Wall -Wextra

objects = src/mysh.o src/builtins.o src/io_helpers.o

mysh: $(objects)
	$(CC) $(LDFLAGS) -o $@ $(objects) $(LDLIBS)

src/mysh.o src/builtins.o: src/builtins.h
$(objects): src/io_helpers.h

.PHONY: clean
clean:
	$(RM) mysh $(objects)
