#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include "utility.h"
#include <fcntl.h>     // For open(), O_RDONLY, O_WRONLY, O_CREAT, O_TRUNC
#include <sys/types.h> // For pid_t
#include <sys/wait.h>  // For waitpid()

#define MAX_INPUT_SIZE 1024

void display_prompt() {
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s> ", cwd);
    } else {
        perror("getcwd");
    }
}

int main(int argc, char *argv[]) {
    char shell_path[PATH_MAX];
    realpath(argv[0], shell_path);
    setenv("shell", shell_path, 1);

    char input[MAX_INPUT_SIZE];

    if (argc == 2) {
        FILE *batchFile = fopen(argv[1], "r");
        if (!batchFile) {
            perror("Error opening batch file");
            return 1;
        }

        while (fgets(input, MAX_INPUT_SIZE, batchFile)) {
            input[strcspn(input, "\n")] = 0;
            execute_command(input);
        }

        fclose(batchFile);
        return 0;
    }

    while (1) {
        display_prompt();

        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\n")] = 0;
        execute_command(input);
    }

    return 0;
}
