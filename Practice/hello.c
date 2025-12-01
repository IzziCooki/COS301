#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[]){
    printf("Hello my name is %s and my pid is %d. I have been sent %d parameterds \n \n", argv[0], getpid(), argc);
    printf("The parameters are: \n");
    for(int i = 0; i < argc; i++){
        printf("Parameter %d: %s \n", i, argv[i]);
    }   
    return 0;
}