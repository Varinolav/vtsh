#include <stdlib.h>
#include <string.h>

char** parse(char* line) {
    const char* delim = " \t\n";
    size_t n = 0;
    size_t cap = strlen(line) / 2 + 2;

    char** words = malloc(cap * sizeof(*words));

    char* token = strtok(line, delim);
    while (token != NULL) {
        words[n] = token;
        n++;
        token = strtok(NULL, delim);
    }
    words[n] = NULL;

    return words;
}

int count_cmds(char** argv) {
    int n = 1;
    for (char** w = argv; *w != NULL; w++) {
        if (strcmp(*w, "|") == 0) {
            n++;
        }
    }
    return n;
}

char*** split_pipe(char** argv, int* n) {
    *n = count_cmds(argv);
    char*** cmds = malloc(*n * sizeof(*cmds));

    int k = 0;
    cmds[k] = argv;
    k++;
    for (int i = 0; argv[i] != NULL; i++) {
        if (strcmp(argv[i], "|") == 0) {
            argv[i] = NULL;
            cmds[k] = &argv[i + 1];
            k++;
        }
    }

    return cmds;
}
