#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <limits.h>

#define MAX_TOKENS 128

static void trim_newline(char *s) {
	size_t l = strlen(s);
	if (l > 0 && s[l-1] == '\n') s[l-1] = '\0';
}

static int parse_line(char *line, char *tokens[], int max_tokens) {
	int count = 0;
	char *saveptr = NULL;
	char *tok = strtok_r(line, " \t", &saveptr);
	while (tok != NULL && count < (max_tokens -1)) {
		tokens[count++] = tok;
		tok = strtok_r(NULL, " \t", &saveptr);
	}
	tokens[count] = NULL;
	return count;
}

int main(void) {
	char *line = NULL;
	size_t linecap = 0;
	ssize_t linelen;

	while(1) {
		char cwd[PATH_MAX];
		if (getcwd(cwd, sizeof(cwd)) == NULL) {
			printf("shell> ");
		} else {
			printf("%s $ ", cwd);
		}
		fflush(stdout);

		linelen = getline(&line, &linecap, stdin);
		if (linelen == -1) {
			/* EOF (Ctrl-D) or error - exit shell cleanly */
			if (feof(stdin)) { 
				putchar('\n');
				break;
			} else {
				perror("getline");
				break;
			}
		}

		trim_newline(line);
		
        	char *p = line;
        	while (*p && (*p == ' ' || *p == '\t')) p++;
       	 	if (*p == '\0') continue;

		char *tokens[MAX_TOKENS];
		int ntokens = parse_line(line, tokens, MAX_TOKENS);
       		if (ntokens == 0)
			 continue;
		/* Builtin: exit */
		if (strcmp(tokens[0], "exit") == 0) {
			break;
		}

		if (strcmp(tokens[0], "cd") == 0) {
            		if (ntokens == 1) {
                		/* no argument: go to HOME */
                		char *home = getenv("HOME");
                		if (!home) {
                    			fprintf(stderr, "cd: HOME not set\n");
                		} else if (chdir(home) != 0) {
                    			perror("cd");
                		}
            		} else {
                		if (chdir(tokens[1]) != 0) {
                    			perror("cd");
                		}
            		}
            		continue; /* prompt again */
        	}

		pid_t pid = fork();
		if (pid < 0) {
			/* fork error */
			perror("fork");
			continue;
		} else if (pid == 0) {
			char path[PATH_MAX];
			if (snprintf(path, sizeof(path), "/bin/%s", tokens[0]) >= (int)sizeof(path)) {
                		fprintf(stderr, "Command name too long\n");
                		_exit(EXIT_FAILURE);
            		}
			
            		if (access(path, X_OK) != 0) {
                		fprintf(stderr, "%s: command not found in /usr/bin or not executable\n", tokens[0]);
                		_exit(EXIT_FAILURE);
            		}

            		execv(path, tokens);
            		perror("execv");
            		_exit(EXIT_FAILURE);
        	} else {
            		int status;
            		pid_t w = waitpid(pid, &status, 0);
            		if (w == -1) {
                		perror("waitpid");
            		} else {
                		if (WIFEXITED(status)) {
                    			printf("child exited with status %d\n", WEXITSTATUS(status));
                		} else if (WIFSIGNALED(status)) {
                    			printf("child killed by signal %d\n", WTERMSIG(status));
                		}
            		}
        	}
    	}

    	free(line);
    	return EXIT_SUCCESS;	
}
