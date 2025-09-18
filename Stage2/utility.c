#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "utility.h"

void execute_command(char *input) {
    char *args[100];
    char *input_file = NULL, *output_file = NULL;
    int append_mode = 0, background = 0;
    int i = 0;

    char *token = strtok(input, " ");
    while (token != NULL) {
        if (strcmp(token, "<") == 0) {
            token = strtok(NULL, " ");
            input_file = token;
        } else if (strcmp(token, ">") == 0) {
            token = strtok(NULL, " ");
            output_file = token;
            append_mode = 0;
        } else if (strcmp(token, ">>") == 0) {
            token = strtok(NULL, " ");
            output_file = token;
            append_mode = 1;
        } else if (strcmp(token, "&") == 0) {
            background = 1;
            break;
        } else {
            args[i++] = token;
        }
        token = strtok(NULL, " ");
    }
    args[i] = NULL;

    if (args[0] == NULL) return;

    // Handle internal commands
    if (strcmp(args[0], "cd") == 0) {
        change_directory(args[1]);
        return;
    } else if (strcmp(args[0], "clr") == 0) {
        clear_screen();
        return;
    } else if (strcmp(args[0], "dir") == 0) {
        list_directory(args[1]);
        return;
    } else if (strcmp(args[0], "environ") == 0) {
        print_environment();
        return;
    } else if (strcmp(args[0], "echo") == 0) {
        echo_input(args + 1);
        return;
    } else if (strcmp(args[0], "help") == 0) {
        display_help();
        return;
    } else if (strcmp(args[0], "pause") == 0) {
        pause_shell();
        return;
    } else if (strcmp(args[0], "quit") == 0) {
        exit(0);
    }

    // Handle external commands
    pid_t pid = fork();
    if (pid == 0) { // Child process
        // Handle input redirection
        if (input_file) {
            int fd = open(input_file, O_RDONLY);
            if (fd == -1) {
                perror("Error opening input file");
                exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }

        // Handle output redirection
        if (output_file) {
            int fd = open(output_file, O_WRONLY | O_CREAT | (append_mode ? O_APPEND : O_TRUNC), 0644);
            if (fd == -1) {
                perror("Error opening output file");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        execvp(args[0], args);
        perror("Command execution failed");
        exit(1);
    } else if (pid > 0) { // Parent process
        if (!background) {
            waitpid(pid, NULL, 0);
        } else {
            printf("Process running in background: %d\n", pid);
        }
    } else {
        perror("Fork failed");
    }
}

void change_directory(char *path) {
    if (path == NULL) {
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        printf("Current directory: %s\n", cwd);
    } else {
        if (chdir(path) != 0) {
            perror("cd failed");
        }
    }
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape sequence to clear screen
}

void list_directory(char *path) {
    if (path == NULL) path = "."; // Default to current directory
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("dir");
        return;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        printf("%s  ", entry->d_name);
    }
    printf("\n");
    closedir(dir);
}

void print_environment() {
    extern char **environ;
    for (char **env = environ; *env; env++) {
        printf("%s\n", *env);
    }
}

void echo_input(char *input[]) {
    for (int i = 0; input[i] != NULL; i++) {
        printf("%s ", input[i]);
    }
    printf("\n");
}

void display_help() {
    system("more help.txt"); // Assumes a help file exists
}

void pause_shell() {
    printf("Press Enter to continue...");
    while (getchar() != '\n');
}

