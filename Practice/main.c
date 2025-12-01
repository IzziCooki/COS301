#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>


// Creates a child process that uses execv to run another program (hello).

int main() {
    int ret;
    char *argvec[3];
    argvec[0] = "./hello";
    argvec[1] = "Parameter_from_execv";
    argvec[2] = NULL;
    ret = fork();
    if (ret != 0){
        wait(NULL);
        printf("Final process by parent");
        return 0;
    } else {
        printf("Child process PID: %d\n", getpid());
        execv(argvec[0], argvec);
    }

    perror("execv failed");
    return 1;

}