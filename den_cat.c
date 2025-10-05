/*
 * den_cat.c
 *
 *  Created on: 2 окт. 2025 г.
 *      Author: administrator
 */
#include <stdio.h>    // printf, fgets, fopen, fclose
#include <stdlib.h>   // exit
#include <string.h>   // strcmp
#include <unistd.h>
#include <limits.h>
#include "utils.h"

#define MAX_PATHES 10

// den_cat structs and prototypes

typedef struct {
	int numerate_lines;
	char **files;
	int files_count;
}den_cat_PARAMS;

void init_cat_params(
	den_cat_PARAMS *params,
	char *argv[]
);

void print_echo_no_numerate(
	den_cat_PARAMS *params
);

void print_echo_numerate(
	den_cat_PARAMS *params
);

void print_files_no_numerate(
	char **files,
	int file_count
);

void print_files_numerate(
	char **files,
	int file_count
);

// Our den_cat will be able to
// - simple echo 		(cat)
// - read files			(cat file)
// - concatenate files	(cat file1, file2, ..)
// - numerate lines		(-n)

int main(int argc, char *argv[]) {
	sleep(4);
	den_cat_PARAMS params = {0};
	char *files[MAX_PATHES];

	params.files = files;
	init_cat_params(&params, argv);

	if (params.numerate_lines) {
		if (argc == 2) {
			print_echo_numerate(&params);
		}
		else {
			print_files_numerate(params.files, params.files_count);
		}
	}

	else {
		if (argc == 1) {
			print_echo_no_numerate(&params);
		}
		else {
			print_files_no_numerate(params.files, params.files_count);
		}
	}

	// Release memory from strdup
	for (int i = 0; i < params.files_count; i++) {
	    free(params.files[i]);
	}

    return 0;
}

void init_cat_params(
	den_cat_PARAMS *params,
	char *argv[]
) {
	int files_count = 0;
	char **p_argv = argv + 1;	// skip cat - argv[0]
	while (*p_argv) {
		if ((*p_argv)[0] == '-' && strchr(*p_argv, 'n') != NULL) params->numerate_lines = 1;
		else {
			if (files_count < MAX_PATHES) {
				params->files[files_count] = strdup(*p_argv);
				files_count++;
			}
			else {
				fprintf(stderr, "Too much files, it should be %d or less!\n", MAX_PATHES);
				exit(1);
			}
		}
		p_argv++;
	}
	params->files_count = files_count;
}

void print_echo_no_numerate(
	den_cat_PARAMS *params
) {
	char buffer[MAX_INPUT];
	while(fgets(buffer, sizeof(buffer), stdin)) {
		printf("%s", buffer);
	}
}

void print_echo_numerate(
	den_cat_PARAMS *params
) {
	char buffer[MAX_INPUT];
	int line_count = 0;
	while(fgets(buffer, sizeof(buffer), stdin)) {
		printf("%d %s", ++line_count, buffer);
	}
}

void print_files_numerate(
	char **files,
	int file_count
) {
	char buffer[MAX_INPUT];
	int line_count;
	FILE *f;
	for (int i = 0; i < file_count; i++) {
		f = fopen(files[i], "r");
		if (!f) {
			printf("Failed to open file %s, skipping..\n", files[i]);
			continue;
		}
		while (fgets(buffer, sizeof(buffer), f)) {
			printf("%d %s",++line_count, buffer);
		}
		fclose(f);
	}
}

void print_files_no_numerate(char **files, int file_count) {
	char buffer[MAX_INPUT];
	FILE *f;
	for (int i = 0; i < file_count; i++) {
		f = fopen(files[i], "r");
		if (!f) {
			printf("Failed to open file %s, skipping..\n", files[i]);
			continue;
		}
		while (fgets(buffer, sizeof(buffer), f)) {
			printf("%s", buffer);
		}
		fclose(f);
	}
}

