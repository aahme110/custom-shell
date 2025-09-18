#ifndef CUSTOMSHELL_H
#define CUSTOMSHELL_H

void parse_input(char *input, char **args);
void change_directory(char *path);
void clear_screen();
void list_directory(char *path);
void print_environment();
void echo_command(char **args);
void display_help();
void pause_shell();
void execute_command(char *input);

#endif

