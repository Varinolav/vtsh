#pragma once

char** parse(char* line);
int count_cmds(char** argv);
char*** split_pipe(char** argv, int* n);
