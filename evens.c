#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc <2) {
        printf("must provide number of times");
    }
    char *end;
    int times = strtol(argv[1],&end,10);
    for (int i = 0; i < times; i +=2) {
        printf("\t%d\n", i);
    }
}
