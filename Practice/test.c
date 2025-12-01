#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <stdlib.h>

// This program executes another program called "main" using execv.

int main(){
    char *argvec[3];
    argvec[0] = "./hello";
    argvec[1] = "Parameter_from_execv";
    argvec[2] = NULL;
    execv(argvec[0], argvec);
    perror("execv failed");
    return 1;
}