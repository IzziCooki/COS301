#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>


// Creates a child process that uses execv to run another program (hello).

int main() {
    int ret_value;
    int ret;
    char buf[80];
    char *argvec[3];
    ret_value = read(0, buf, 80);
    if (ret_value > 0 && buf[ret_value - 1] == '\n') {
        buf[ret_value - 1] = '\0'; // remove trailing newline
    }
    argvec[0] = buf;
    argvec[1] = "Hello_from_main";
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