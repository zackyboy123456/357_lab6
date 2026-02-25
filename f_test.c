#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

int main(int argc,char* argv[]) {
    if (argc <2) {
        printf("must provide number of times");
    }
    char *end;
    int times = strtol(argv[1],&end,10);

        pid_t pid;
        pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }

        if (pid == 0) {
            printf("odd numbers \n");
            for (int i = 1; i <= times; i+= 2) {
                printf("%d\n",i);
            }
            exit(0);
        }
        else {
            printf("even numbers \n");
            for (int i = 0; i <= times; i+= 2) {
                printf("\t%d\n",i);
            }
            wait(NULL);
        }
        return 0;
    }

