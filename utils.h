/*
 * utils.h
 *
 *  Created on: 1 окт. 2025 г.
 *      Author: administrator
 */

#ifndef UTILS_H_
#define UTILS_H_

#define INTRO "den_shell>>"
#define MAX_COMMAND_SIZE 16
#define MAX_ARGS 10

// To avoid multiple definition,  we use the variable in utils.c
extern char *ALLOWED_COMMANDS[];

void execute_command(const char *command, char *argv[]);
int is_in(const char* stroke, char* array[]);



#endif /* UTILS_H_ */
