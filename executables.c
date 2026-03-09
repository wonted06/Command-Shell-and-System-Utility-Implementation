#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>

#define MAX_PATH 1024

void list_executables(char *dir_path) {

	DIR *dir = opendir(dir_path);
	if (dir == NULL) {
		perror(dir_path);
		return;
	}

	struct dirent *entry;

	while ((entry = readdir(dir)) != NULL) {

		char fullpath[MAX_PATH];
		snprintf(fullpath, sizeof(fullpath), "%s/%s", dir_path, entry->d_name);
		
		struct stat sb;
		
		if (stat(fullpath, &sb) == 0) {

			if (S_ISREG(sb.st_mode) && (sb.st_mode & S_IXUSR)) {
				printf("%s\n", fullpath);
			}
		}
	}
	closedir(dir);
}

void process_argument(char *arg) {

	char *dir = strtok(arg, ":");
	
	while (dir != NULL) {
		list_executables(dir);
		dir = strtok(NULL, ":");
	}
}

int main(int argc, char *argv[]) {
	
	/* No arguments -> use cwd */
	if (argc == 1) {
		list_executables(".");
		return 0;
	}

	for(int i = 1; i < argc; i++) {
		
		char *argcopy = strdup(argv[i]);

		if (strchr(argcopy, ':') != NULL) {
			process_argument(argcopy); // Split PATH-like lists
		} else {
			list_executables(argcopy); // Simple single directory 
		}
		
		free(argcopy);
	}
	
	return 0;
}



