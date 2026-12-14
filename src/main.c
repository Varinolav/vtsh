#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "executor.h"
#include "parser.h"
#include "vtsh.h"

int main(void) {
    char* line = NULL;
    size_t cap = 0;
    setvbuf(stdin, NULL, _IONBF, 0);
    for (;;) {
        if (isatty(STDIN_FILENO)) {
            printf("%s", vtsh_prompt());
            fflush(stdout);
        }

        int s = getline(&line, &cap, stdin);
        if (s == -1) {
            break;
        }

        char** argv = parse(line);
        if (argv[0] != NULL) {
            if (strcmp(argv[0], "cd") == 0) {
                chdir(argv[1]);
            } else if (strcmp(argv[0], "exit") == 0) {
                free(argv);
                break;
            } else {
                int n;
                char*** cmds = split_pipe(argv, &n);
                run_pipeline(cmds, n);
                free(cmds);
            }
        }

        free(argv);
    }

    free(line);
    return 0;
}