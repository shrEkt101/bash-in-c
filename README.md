# mysh

A small Unix shell written in C. It runs programs from `PATH` in child processes and handles commands like `cd`, `ls`, `cat`, `wc`, and `echo` internally.

## Build and run

Use a Unix-like system with Make and a C compiler.

```sh
make
./mysh
```

```text
mysh$ name=world
mysh$ echo hello $name
hello world
mysh$ /bin/echo external command
external command
mysh$ exit
```

The shell uses whitespace-delimited arguments. Variable expansion works in the `echo` builtin. Quoting, pipes, redirection, and job control are outside the current scope.

## Source

- [`src/mysh.c`](src/mysh.c) reads commands, handles variable assignments, and dispatches builtins and external commands.
- [`src/builtins.c`](src/builtins.c) implements the builtins, stores shell variables in a linked list, and uses `fork`, `execvp`, and `waitpid` to run external programs.
- [`src/io_helpers.c`](src/io_helpers.c) reads bounded input lines and splits commands into arguments. 
