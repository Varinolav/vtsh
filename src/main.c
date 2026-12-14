#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "executor.h"
#include "llm.h"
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
            } else if (strcmp(argv[0], "ask") == 0) {
                llm_ask_words(argv + 1);
            } else if (strcmp(argv[0], "persona") == 0) {
                llm_set_persona(argv + 1);
            } else {
                int n;
                char*** cmds = split_pipe(argv, &n);
                int status = run_pipeline(cmds, n);
                free(cmds);

                if (status == 127 && isatty(STDIN_FILENO)) {
                    char text[2048];
                    snprintf(
                        text,
                        sizeof(text),
                        "Я ввёл в терминал команду %s, а её не существует. "
                        "Ответь ОДНОЙ короткой фразой до 15 слов: беззлобная "
                        "шутка про ошибку и подсказка правильной команды в "
                        "обратных кавычках. Не объясняй, что делает команда. "
                        "Если команда набрана русскими буквами, это английская "
                        "команда в русской раскладке. Если угадать невозможно, "
                        "честно пошути, что не понял. Примеры: sl -> Паровозик "
                        "уехал без тебя. Хотел `ls`? ; ды -> Раскладку "
                        "переключать не пробовал? Это `ls`. ; gti status -> "
                        "Буквы поссорились, помирю их: `git status`. ; cd.. -> "
                        "Пробел тоже хочет жить: `cd ..`. ; ывфывфыв -> Это "
                        "команда или кот прошёлся по клавиатуре?",
                        argv[0]
                    );
                    llm_ask(text);
                }
            }
        }

        free(argv);
    }

    free(line);
    return 0;
}