#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("must provide number of times\n");
        return 1;
    }

    char *end;
    int times = strtol(argv[1], &end, 10);

    if (times < 1) {
        printf("N must be positive\n");
        return 1;
    }

    pid_t pid;

    /* first child: odds */
    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execl("./final_odds", "final_odds", argv[1], NULL);
        perror("execl odds");
        exit(1);
    }

    /* second child: evens */
    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execl("./final_evens", "final_evens", argv[1], NULL);
        perror("execl evens");
        exit(1);
    }

    /* parent waits for both */
    wait(NULL);
    wait(NULL);

    return 0;
}
