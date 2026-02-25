#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include<string.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: input_program, output_file\n");
        printf("if program has aditional arguments command neds put at end\n");
        return 1;
    }
    int fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return 1;
    }
    if (dup2(fd, STDOUT_FILENO) < 0) {
        perror("dup2");
        return 1;
    }

    close(fd);
    char *update[argc -1]; 
    update[0]= argv[1];
    for(int i = 3;i < argc; i++){
    	update[i - 2] = argv[i];
    }
    
    update[argc - 2] = NULL; 
    execv(argv[1], update);
    perror("exec");
    return 1;
    }


