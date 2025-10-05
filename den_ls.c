/*
 * den_ls.c
 *
 *  Created on: 2 окт. 2025 г.
 *      Author: administrator
 */
#include <stdlib.h>
#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <pwd.h>    // для getpwuid(), struct passwd
#include <grp.h>    // для getgrgid(), struct group
#include <time.h>
#include "utils.h"

#define MAX_PATH 1024
#define MAX_DIRS 12
#define PERMISSIONS_STR_LEN 11

// den_ls structures and prototypes

// Struct modifies output behavior
typedef struct {
	int hidden_folders;						// -a
	int all_info;							// -l
	int file_symbols;						// -F, / for folders, * for files etc.
	int recursive;							// -R
	char *path;								// path could be written in any place in argv, so we save it her
}den_ls_PARAMS;

void init_ls_params(
		den_ls_PARAMS *params,
		char *argv[]
);

void get_permission_line(
		mode_t st_mode,
		char* buffer
);

void print_type_symbol(
		struct stat *path_stat
);

void print_long_format(
		char *filename,
		struct stat *path_stat
);

void print_folder_contents (
		den_ls_PARAMS *params,
		char *current_folder
);


// format ls <path> -<args>
int main(int argc, char *argv[]) {
	// To test nice, cause ls is fast
	//sleep(4);

	den_ls_PARAMS params = {0};

	init_ls_params(&params, argv);
	print_folder_contents(&params, params.path);

    return 0;
}

void init_ls_params(den_ls_PARAMS *params, char *argv[]) {

	printf("Flags for den_ls: \n");

	char **p = argv + 1;										// start from second element, first is command
	while (*p) {
		printf("%s\n", *p);
		if ((*p)[0] == '-') {									// or **p = '-'
			if (strchr(*p, 'l') != NULL) {
				params->all_info = 1;
			}
			if (strchr(*p, 'a') != NULL) {
				params->hidden_folders = 1;
			}
			if (strchr(*p, 'F') != NULL) {
				params->file_symbols = 1;
			}
			if (strchr(*p, 'R') != NULL) {
				params->recursive = 1;
			}
		}
		else if ((*p)[0] != '-' && params->path != NULL) {
			fprintf(stderr, "Found one more path, cannot handle multiple pathes!\n");
			exit(1);
		}
		else {
			params->path = *p;								//	basic den_ls stores one path
		}
		p++;
	}
	if (params->all_info) 		printf("all_info ");
	if (params->hidden_folders)	printf("hidden_folders ");
	if (params->file_symbols) 	printf("file_symbols ");
	if (params->recursive) 		printf("recursive ");

	printf("\n");
}

void get_permission_line(mode_t st_mode, char* buffer) {
	// Find out file type
	if(S_ISDIR(st_mode)) 	buffer[0] = 'd';		// директория (d)
	else if(S_ISLNK(st_mode)) 	buffer[0] = 'l';	// символическая ссылка (l)
	else if(S_ISCHR(st_mode)) 	buffer[0] = 'c';	// символьное устройство (c)
	else if(S_ISBLK(st_mode)) 	buffer[0] = 'b';	// блочное устройство (b)
	else if(S_ISFIFO(st_mode)) 	buffer[0] = 'p';	// FIFO/канал (p)
	else if(S_ISSOCK(st_mode)) 	buffer[0] = 's';	// сокet (s)
	else buffer[0] = '-';  							// обычный файл (-)

	// S_IRUSR - State Inteface Read USeR
	buffer[1] = (st_mode & S_IRUSR) ?  'r' :  '-';
	buffer[2] = (st_mode & S_IWUSR) ?  'w' :  '-';
	buffer[3] = (st_mode & S_IXUSR) ?  'x' :  '-';

	buffer[4] =(st_mode & S_IRGRP) ?  'r' :  '-';
	buffer[5] =(st_mode & S_IWGRP) ?  'w' :  '-';
	buffer[6] =(st_mode & S_IXGRP) ?  'x' :  '-';

	buffer[7] =(st_mode & S_IROTH) ?  'r' :  '-';
	buffer[8] =(st_mode & S_IWOTH) ?  'w' :  '-';
	buffer[9] =(st_mode & S_IXOTH) ?  'x' :  '-';

	buffer[10] = '\0';
}

void print_type_symbol(
		struct stat *path_stat
) {
	if (S_ISDIR(path_stat->st_mode)) {
		printf("/");
	}
	else if (path_stat->st_mode & S_IXUSR) {
		printf("*");
	}
	else if (S_ISLNK(path_stat->st_mode)) {
			printf("@");
		}
	else if (S_ISFIFO(path_stat->st_mode)) {
			printf("|");
		}
	else if (S_ISSOCK(path_stat->st_mode)) {
			printf("=");
		}
}

void print_long_format(
		char *filename,
		struct stat *path_stat
) {
	// Form permissions
	char buffer[PERMISSIONS_STR_LEN];
	get_permission_line(path_stat->st_mode, buffer);


	// Initialize user and group structs to get their names
	struct passwd *pw = getpwuid(path_stat->st_uid);
	struct group *gr = getgrgid(path_stat->st_gid);

	// Get time without \n
	char *time_str = ctime(&path_stat->st_mtime);
	time_str[strlen(time_str) - 1] = '\0';

	printf(
		"Rights: %s Links to file: %lu Created by: %s Group: %s Size: %lu Create date: %s Name: %s",
		buffer,
		(unsigned long)path_stat->st_nlink,
		pw ? pw->pw_name : "?",
		gr ? gr->gr_name : "?",
		(unsigned long)path_stat->st_size,
		time_str ? time_str : "?",
		filename
	);
}

// DO NOT TEST ON LOOP FOLDERS IT WILL CRASH

void print_folder_contents (
		den_ls_PARAMS *params,					// path here stands for path to base dir
		char *current_folder					// path here stands for current dir in recursion
) {
	struct dirent *data = NULL;					// store directory's contents
	struct stat path_stat;
	DIR *dir = opendir(current_folder);
	if (!dir) {
		fprintf(stderr, "Failed to open %s !\n", current_folder);
		exit(1);
	}

	char relative_path[MAX_PATH];

	if (params->recursive) {
		if (strcmp(params->path, current_folder) == 0) {
			strcpy(relative_path, ".");
		}
		else {
			// get the relative path
			snprintf(relative_path, sizeof(relative_path), ".%s", current_folder + strlen(params->path));
		}
		printf("Contents of %s:\n", relative_path);
	}

	// Recursion mustn't stop printing other files after directory was found
	// So we have to store them (dirs) in an array
	char *delayed_dirs[MAX_DIRS];
	int delayed_dirs_count = 0;

	while ((data = readdir(dir)) != NULL) {

		if ((data->d_name[0] == '.') && !params->hidden_folders) continue;	// if we found a hidden folder and got no -a

		char fullpath[MAX_PATH];

		// Get the absoulute path to file or directory
		snprintf(fullpath, sizeof(fullpath), "%s/%s", current_folder, data->d_name);
		stat(fullpath, &path_stat);

		// Check if -l needed
		if (params->all_info) {
			print_long_format(data->d_name, &path_stat);
		}
		else {
			printf("%s", data->d_name);
		}

		// Check if -F needed
		if (params->file_symbols) {
			print_type_symbol(&path_stat);
		}
		printf("\n");

		// If we are in a recursion
		if (S_ISDIR(path_stat.st_mode) && params->recursive) {
			if (strcmp(data->d_name,".") != 0 && strcmp(data->d_name,"..") != 0) {
				delayed_dirs[delayed_dirs_count] = strdup(fullpath);
				delayed_dirs_count++;
			}
		}
	}

	// When we are done with printing files, we can recursively look throw delayed dirs
	for(int i = 0; i < delayed_dirs_count; i++) {
		print_folder_contents(params, delayed_dirs[i]);
		free(delayed_dirs[i]);
	}

	closedir(dir);
}

