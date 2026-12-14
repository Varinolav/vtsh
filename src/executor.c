#include <errno.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int run_pipeline(char*** cmds, int n) {
    pid_t pids[n];
    int prev = -1;

    for (int i = 0; i < n; i++) {
        int last = (i == n - 1);
        // 0 чтение 1 запись
        int fd[2];

        if (!last) {
            pipe(fd);
        }

        pids[i] = fork();
        if (pids[i] == 0) {
            if (prev != -1) {
                dup2(prev, STDIN_FILENO);
                close(prev);
            }
            if (!last) {
                dup2(fd[1], STDOUT_FILENO);
                close(fd[0]);
                close(fd[1]);
            }
            execvp(cmds[i][0], cmds[i]);
            if (errno == ENOENT) {
                printf("Command not found\n");
                fflush(stdout);
                _exit(127);
            }
            perror(cmds[i][0]);
            _exit(126);
        }

        if (prev != -1)
            close(prev);
        if (!last) {
            close(fd[1]);
            prev = fd[0];
        }
    }

    int status = 0;
    for (int i = 0; i < n; i++) {
        while (waitpid(pids[i], &status, 0) == -1) {
            if (errno != EINTR) {
                perror("waitpid");
                return 1;
            }
        }
    }

    return WEXITSTATUS(status);
}
