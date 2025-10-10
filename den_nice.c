/*
 * den_killall.c
 *
 *  Created on: 2 окт. 2025 г.
 *      Author: administrator
 */
#include <stdio.h>      // printf, fprintf
#include <stdlib.h>     // exit, atoi
#include <unistd.h>     // fork, exec, nice
#include <string.h>     // strcmp
#include <sys/resource.h> // setpriority, getpriority
#include <sys/wait.h>
#include <limits.h>
#include "utils.h"

#define MAX_ARGS 10
#define DECIMAL_BASE 10

// den_nice structs and prototypes

typedef struct {
	int priority;
	char **command;
	int command_count;
}den_nice_PARAMS;

void init_nice_params(
	den_nice_PARAMS *params,
	char *argv[]
);

int main(int argc, char *argv[]) {
    den_nice_PARAMS params = {0};
    char *command[MAX_ARGS];
    params.command = command;
    init_nice_params(&params, argv);

    // Start child process
    pid_t pid = fork();

    // Child process
    if (pid == 0) {
        // 1. УСТАНОВИТЬ ПРИОРИТЕТ (для любого процесса)
        if (setpriority(PRIO_PROCESS, 0, params.priority) == -1) {
            perror("Setpriority failed");
            exit(1);
        }

        // 2. ЗАПУСТИТЬ КОМАНДУ
        if (is_in(params.command[0], ALLOWED_COMMANDS)) {
            execute_command(params.command[0], params.command);  // твои команды
        } else {
            execvp(params.command[0], params.command);  // внешние программы
            perror("Exec failed");
            exit(1);
        }
        exit(0);
    }
    // Parent waits for child to end the process
    else if (pid > 0) {
        wait(NULL);
    }
    else {
        fprintf(stderr, "Fork failed!\n");
        exit(1);
    }

    for(int i = 0; i < params.command_count; i++) {
        free(params.command[i]);
    }
    return 0;
}

void init_nice_params(
	den_nice_PARAMS *params,
	char *argv[]
) {
	int command_count = 0;
	char **p = argv + 1;		// skip argv[0] (den_cat)
	int set_priority = 0;
	while (*p) {

		if ((*p)[0] == '-' && strchr(*p, 'n') != NULL && set_priority == 0) {

			// Check if there is some argument after -n
			if (*(p + 1) != NULL) {
				long priority = 0;
				char *endptr;
				priority = strtol(*(p + 1), &endptr, DECIMAL_BASE);

				// Check if the value after -n has decimal type
				if (*endptr != '\0') {
					fprintf(stderr, "Error, %s is not a number!\n", *(p + 1));
					exit(1);
				}

				// Check if wanted priority is legal
				if (priority < 0) {
					fprintf(stderr, "Error, access to priority %ld denied!\n", priority);
					exit(1);
				}

				params->priority = priority;
				set_priority = 1;

				// skip next argument because we already read it
				p++;
			}
			else {
				fprintf(stderr, "Error, no argument after -n!\n");
			}
		}
		else {
			params->command[command_count] = strdup(*p);
			if (command_count < MAX_ARGS)
				command_count++;
			else {
				fprintf(stderr, "Error, too much arguments, more than %d!\n", MAX_ARGS);
				exit(1);
			}
		}

		p++;
	}
	if (command_count < 2) { // dont count argv[0]
		fprintf(stderr, "Error, arguments are less than 2!\n");
		exit(1);
	}
	params->command_count = command_count;
	params->command[command_count] = NULL;
}

