/*
 * den_shell.c
 *
 *  Created on: 1 окт. 2025 г.
 *      Author: administrator
 */

#include <stdio.h>      // printf, fgets, perror
#include <stdlib.h>     // exit, malloc, free
#include <string.h>     // strtok, strcmp, strlen
#include <unistd.h>     // fork, exec, getpid, chdir
#include <sys/wait.h>   // wait, waitpid
#include <signal.h>     // signal, kill
#include <limits.h>
#include "utils.h"


int main() {

    // Handle commands from the terminal in infinite loop
	while(1) {

		char buffer[MAX_INPUT];

		// Invitation to type a command
		printf(INTRO);
		fflush(stdout);												// Forcely push the upper msg
		if(fgets(buffer, sizeof(buffer), stdin) == NULL) {			// Read from console input
			break;
		}

		// Change \n to \0 at the end of file

		buffer[strcspn(buffer, "\n")] = '\0';

		char *argv[MAX_ARGS];

		int i = 0;
		argv[i] = strtok(buffer, " ");								// send 1st part of buffer till space
		while(argv[i] != NULL && i < MAX_ARGS - 1) {
			i++;
			argv[i] = strtok(NULL, " ");							// send i part of buffer till space
		}
		argv[i] = NULL;												// last element should be NULL

		// If input is empty
		if (argv[0] == NULL)
			continue;

		// Divide the process in two branches
		pid_t pid = fork();

		// Child branch will do all the work
		if (pid == 0) {

			// Find out if we can run this command
			if (is_in(argv[0], ALLOWED_COMMANDS)) {
				execute_command(argv[0], argv);
			}
			else {
				fprintf(stderr, "Cannot run command %s :( \n", argv[0]);
				// If we dont end the process, our child will fork its process -> make a new child and so on
				exit(1);
			}
		}
		// We will wait for child to end its work
		if (pid > 0) {
			wait(NULL);
		}
		else {
			fprintf(stderr, "Bad Fork!");
		}
	}
    return 0;
}

