#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/wait.h>
#include<string.h>

int main() {
	int ChildPID, ChildRetCode;
	while(1) {
		char command[128];
		printf("Command: ");
		scanf("%s", command);
		if (strcmp(command, "pwd") == 0 || strcmp(command, "ls") == 0) {
			ChildPID = fork();
			if(ChildPID == 0) {
				execlp(command, command, NULL);
				perror(command);
				_exit(EXIT_FAILURE);
			}
			else {
				wait(&ChildRetCode);
				if(ChildRetCode != 0) {
					fprintf(stderr, "Error in Child Process, Return Code: %d\n", ChildRetCode);
				}
			}
		}
		else if (strcmp("cd", command) == 0) {
			char dir[512];
			printf("Directory: ");
			scanf("%s", dir);
			if(chdir(dir) == -1) {	
				perror("cd");
			}
		}
		else if (strcmp("exit", command) == 0) {
			int ExitCode;
			printf("Exit Code: ");
			scanf("%d", &ExitCode);
			exit(ExitCode);

		}
		else {
			printf("Not regular command\n");
			ChildPID = fork();
			if(ChildPID == 0) {
				execlp(command, command, NULL);
				perror(command);
				_exit(EXIT_FAILURE);
			}
			else {
				wait(&ChildRetCode);
				if(ChildRetCode != 0) {
					fprintf(stderr, "Error in Child Process, Return Code: %d\n", ChildRetCode);
				}
			}
		}
	}	

	return 0;
}
