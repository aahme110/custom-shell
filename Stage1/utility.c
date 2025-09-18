#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include "utility.h"

void execute_command(char *input) {
    char *args[100];
    char *token = strtok(input, " ");
    int i = 0;

    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;

    if (args[0] == NULL) return; // No input

    if (strcmp(args[0], "cd") == 0) {
        change_directory(args[1]);
    } else if (strcmp(args[0], "clr") == 0) {
        clear_screen();
    } else if (strcmp(args[0], "dir") == 0) {
        list_directory(args[1]);
    } else if (strcmp(args[0], "environ") == 0) {
        print_environment();
    } else if (strcmp(args[0], "echo") == 0) {
        echo_input(args + 1);
    } else if (strcmp(args[0], "help") == 0) {
        display_help();
    } else if (strcmp(args[0], "pause") == 0) {
        pause_shell();
    } else if (strcmp(args[0], "quit") == 0) {
        exit(0);
    } else {
        printf("Command not found: %s\n", args[0]);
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

