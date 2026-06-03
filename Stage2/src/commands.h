/* stefania omoede ogun
sid: 2370091
I acknowledge the dcu academic integrity policy in this submitted work */

#include "customshell.h"
int clr_command();
int pause_command();
void quit_command();
int help_command();
int cd_command(char* dir);
int environ_command();
void echo_command(char **string);
char execute_file(int argc, char *argv[]);
int call_commands(char* line);
char **tokenize(char *buffer,char**tokens);
void output_arg(char **tokens);
void output_args(char **tokens);