#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {

    char path[] = "/usr/bin/ls";
    char * arg[] = {"ls", NULL};
    char * env[] = {NULL};

    pid_t p = fork();
    if (p < 0) {
        perror("fork fail");
        return(1);
    } else if (p > 0) {
        int status; 
        waitpid(p, &status, 0);
        printf("I am the parent process");
    } else {
        printf("I am the child process. I am now going to execute the ls command.");
        if(execve(path, arg, env) == -1) {
            perror("failed to exuecte path");
        }
    }
    return 0;
}