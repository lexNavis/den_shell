/*
 * den_nice.c
 *
 *  Created on: 2 окт. 2025 г.
 *      Author: administrator
 */
#include <stdio.h>       // printf, fprintf, snprintf
#include <stdlib.h>      // exit, atoi
#include <string.h>      // strcmp, strdup
#include <dirent.h>      // opendir, readdir, closedir
#include <signal.h>      // kill, сигналы (SIGTERM, SIGKILL)
#include <unistd.h>      // getuid
#include <ctype.h>       // isdigit
#include <sys/stat.h>
#include <limits.h>
#include <errno.h>		  // errno :)

#define DECIMAL_BASE 10
#define MAX_PATH 1024
#define PROC_DIR "/proc"

typedef struct {
	int verbose;
	int interactive;		// ask before deleting process
	long signal;
	char *process_name;
}den_killall_PARAMS;

long get_signal_code(char *stroke);
void init_killall_params (
		den_killall_PARAMS *params,
		char *argv[]
);

int main(int argc, char *argv[]) {

	int kill_count = 0;

	// No verbose, SIGTERM, no process_name by default
	den_killall_PARAMS params = {0, 0, 15, NULL};
	init_killall_params(&params, argv);

	DIR *proc_dir = opendir(PROC_DIR);

	// Check files info
	struct stat path_stat;

	// Store file here
	struct dirent *data;

	while ((data = readdir(proc_dir)) != NULL) {
		char fullpath[MAX_PATH];

		snprintf(fullpath, sizeof(fullpath), "%s/%s", PROC_DIR, data->d_name);

		if (stat(fullpath, &path_stat) == -1) continue;

		if (!S_ISDIR(path_stat.st_mode)) continue;

		// If its a dir then find out if its a digit dir (process dir)
		char *char_start;
		long pid = strtol(data->d_name, &char_start, DECIMAL_BASE);

		// Skip dir if its not a process dir
		if (*char_start != '\0') continue;

		// Else we should open /proc/<pid>/comm file to check, if its our process
		snprintf(fullpath, sizeof(fullpath), "%s/%s/comm", PROC_DIR, data->d_name);
		FILE *f_comm = fopen(fullpath, "r");
		if(!f_comm) {
			fprintf(stderr, "Coudn't open file %s\n", fullpath);
			continue;
		}

		char cur_proc[MAX_INPUT];
		if (fgets(cur_proc, sizeof(cur_proc), f_comm) == NULL) {
			fprintf(stderr, "Coudn't read from file %s\n", fullpath);
			continue;
		}
		// fgets add \n to the end of the file, we have to terminate it
		// nl - new line
		char *nl_pos = strchr(cur_proc, '\n');
		if (nl_pos) *nl_pos = '\0';

		if (strcmp(cur_proc, params.process_name) == 0) {
			if (params.interactive) {
				printf("Kill process %ld (%s)? [y/n] ", pid, cur_proc);
				fflush(stdout);
				char ans[16];
				if (fgets(ans, sizeof(ans), stdin)) {
					if (ans[0] != 'y' && ans[0] != 'y')
						continue;
				}
			}
			if(kill(pid, params.signal) == -1) {
				fprintf(stderr, "Killall failed on process %ld:", pid);
				switch (errno) {
				case EPERM:
					fprintf(stderr, " access denied!\n");
					break;
				// If the process has already ended, just dont do anything
				case ESRCH:
					break;
				default:
					fprintf(stderr, " unknown error!\n");
					break;
				}
			}
			else {
				 if (params.verbose) {
					 printf("Successfully sent signal %ld to PID %ld\n", params.signal, pid);
				 }
				kill_count++;
			}
		}
		fclose(f_comm);
	}
	printf("Successfully killed %d processes\n", kill_count);
	//printf("Got code %ld\n", params.signal);
	closedir(proc_dir);
    return 0;
}

long get_signal_code(char *stroke) {
    char *char_start = NULL;
    long code = strtol(stroke, &char_start, DECIMAL_BASE);

    // check if the stroke is a number
    if (*char_start == '\0')
        return code;

    // If not, work with string
    if (strcmp(stroke, "SIGKILL") == 0 || strcmp(stroke, "KILL") == 0)
        return 9;
    else if (strcmp(stroke, "SIGSTOP") == 0 || strcmp(stroke, "STOP") == 0)
        return 19;
    else if (strcmp(stroke, "SIGTERM") == 0 || strcmp(stroke, "TERM") == 0)
        return 15;
    else
        return -1;
}

void init_killall_params (
		den_killall_PARAMS *params,
		char *argv[]
){
	char **p = argv + 1;
	while (*p) {
		// Check for -v and if the flag wasnt upped earlier
		if ((*p)[0] == '-')  {
			if (strchr(*p, 'v') && params->verbose == 0) {
				params->verbose = 1;
				//printf("Verbose mode \n");
			}
			if (strchr(*p, 'i') && params->interactive == 0) {
				params->interactive = 1;
				//printf("Verbose mode \n");
			}
			if (strchr(*p, 's')) {

				if (*(p + 1))
					params->signal = get_signal_code(*(p + 1));

				else {
					fprintf(stderr, "Expected signal after -s, got nothing!\n");
					exit(1);
				}

				if (params->signal == -1) {
					fprintf(stderr, "%s is not a signal!\n", *(p + 1));
					exit(1);
				}

				// Skip next argument
				p++;
			}
		}
		else if (!params->process_name){
			params->process_name = *p;
		}
		else {
			fprintf(stderr, "Too much processs, should be one!\n");
			exit(1);
		}
		p++;
	}
	if (!params->process_name) {
		fprintf(stderr, "No process specified!\n");
		exit(1);
	}
}
