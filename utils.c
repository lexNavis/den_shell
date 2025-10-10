/*
 * utils.c
 *
 *  Created on: 4 окт. 2025 г.
 *      Author: administrator
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "utils.h"

char *ALLOWED_COMMANDS[] = {"den_ls", "den_cat", "den_nice", "den_killall", "den_exit", NULL};  // определение

// Checks if a stroke is in array
int is_in(const char* stroke, char* array[]) {
	char **p = array;
	while (*p) {
		if (strcmp(stroke, *p) == 0) return 1;
		p++;
	}
	return 0;
}

void execute_command(const char *command, char *argv[]) {
	char script[MAX_COMMAND_SIZE];
	snprintf(script, sizeof(script), "./%s", command);

	if(execv(script, argv) == -1) {
		fprintf(stderr, "Execution of ./%s failed. Check file and try again.", command);
		exit(1);
	}
}
