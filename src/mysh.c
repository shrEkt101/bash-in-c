#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/wait.h>
#include <signal.h>

#include "builtins.h"
#include "io_helpers.h"

static void ctrlCHandler(int signo){
    (void) signo;
    write(STDOUT_FILENO, "\n", 1);
    display_message("mysh$ ");
}

int main(void) {
    char input_buf[MAX_STR_LEN + 1];
    char *tokens[MAX_STR_LEN + 1];

    signal(SIGINT, ctrlCHandler);
    for (;;) {
        display_message("mysh$ ");
        ssize_t input_length = get_input(input_buf);
        if (input_length == 0) {
            display_message("\n");
            break;
        }
        if (input_length < 0) {
            continue;
        }

        size_t token_count = tokenize_input(input_buf, tokens);
        if (token_count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "exit") == 0) {
            break;
        }

        char *equals = strchr(tokens[0], '=');
        if (equals != NULL) {
            *equals = '\0';
            if (equals[1] != '\0') {
                def_var(tokens[0], equals + 1);
            }
            continue;
        }

        bn_ptr builtin = check_builtin(tokens[0]);
        if (builtin == NULL) {
            external(tokens, token_count);
        } else if (builtin(tokens) == -1) {
            display_error("ERROR: Builtin failed: ", tokens[0]);
        }
    }

    free_var();
    return 0;
}
