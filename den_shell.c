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

#define MAX_ACTIVE_PROC 10

void process_handler(int signal);


pid_t active_pid = 0;

int main() {
	// track usage of Ctrl+C
	signal(SIGINT, process_handler);
	// В main до цикла:
	signal(SIGTSTP, SIG_IGN);  // игнорировать Ctrl+Z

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

		if (strcmp(argv[0], "den_exit") == 0) {
		    printf("Goodbye!\n");
		    exit(0);
		}

		// Handle restart of process

		int max_restarts = 3;
		int restarts = 0;
		int status;

		while (restarts < max_restarts) {
			// Divide the process in two branches
			active_pid = fork();

			// Child branch will do all the work
			if (active_pid == 0) {
				// New group for child process not to cause shell close
				setpgid(0,0);

				// Find out if we can run this command
				if (is_in(argv[0], ALLOWED_COMMANDS)) {
					execute_command(argv[0], argv);
				}
				else {
					printf("Starting extern command: %s...\n", argv[0]);
					execvp(argv[0], argv);
					fprintf(stderr, "Cannot run command %s :( \n", argv[0]);
				// If we dont end the process, our child will fork its process -> make a new child and so on
					exit(1);
				}
			}
			// We will wait for child to end its work
			if (active_pid > 0) {
				setpgid(active_pid, active_pid);

				// check, how the child has ended his process
				wait(&status);

				// Check status
		        if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
		        // If emergency exit then restart
				    restarts++;
		            printf("Restarting %d/%d...\n", restarts, max_restarts);
		        }
		        else {
				// Else ok, no restart
		            break;
				}

				active_pid = 0;
				}
			else {
				fprintf(stderr, "Bad Fork!");
				break;
			}
		}
		// После цикла:
		if (restarts >= max_restarts) {
		    printf("All restart attempts exhausted for command: %s\n", argv[0]);
		}

	}
    return 0;
}

void process_handler(int sig){
	if (sig == SIGINT) {
		if(active_pid > 0) {
			kill(active_pid, SIGINT);
			active_pid = 0;
		}
	}
}
