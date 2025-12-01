//simpole hello world program
#include <stdio.h>
#include <unistd.h>
int main(int argc, char *argv[]) {
    printf("Hello, World!\n");
    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            printf("Argument %d: %s\n", i, argv[i]);
        };
    }
    return 0;
}