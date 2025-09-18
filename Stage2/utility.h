#ifndef UTILITY_H
#define UTILITY_H

void execute_command(char *input);
void change_directory(char *path);
void clear_screen();
void list_directory(char *path);
void print_environment();
void echo_input(char *input[]);
void display_help();
void pause_shell();

#endif
