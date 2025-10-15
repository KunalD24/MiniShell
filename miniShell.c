#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<stdlib.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 100

int main()
{
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    while(1)
    {
        printf("MiniShell $> ");
        fflush(stdout);

        if(!fgets(line, sizeof(line), stdin))
        {
            break;
        }

        line[strcspn(line,"\n")] = 0;

        if(strlen(line) == 0)
        {
            continue;
        }

        int argc = 0;
        char *token = strtok(line," ");
        while(token != NULL && argc < MAX_ARGS - 1)
        {
            args[argc++] = token;
            token = strtok(NULL," ");
        }
        args[argc] = NULL;

        if (strcmp(args[0], "exit") == 0) 
        {
            printf("Out of the MiniShell.\n");
            break;
        }

        pid_t pid = fork();

        if(pid < 0)
        {
            perror("Fork Failed\n");
        }
        else if(pid == 0)
        {
            if(execvp(args[0], args) == -1)
            {
                perror("execvp failed");
                exit(1);
            }
        }
        else
        {
            wait(NULL);
        }
    }
    return 0;
}