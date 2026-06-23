#include "pipes/main_pipe.h"

int create_main_pipe(int flags) {

    unlink(MAIN_PIPE);

    if (mkfifo(MAIN_PIPE, 0666) == ERROR) {
        perror("[error] could not create main pipe.");
        return ERROR;
    }

    return open_main_pipe(flags);
}


int open_main_pipe(int flags) {

    int fd = open(MAIN_PIPE, flags);

    if (fd == ERROR) {
        perror("[error] could not open main pipe.");
        return ERROR;
    }

    return fd;
}


int destroy_main_pipe(int fd) {

    if (close_main_pipe(fd) == ERROR) return ERROR;

    if (unlink(MAIN_PIPE) == ERROR) {
        perror("[error] could not eliminate main pipe link.");
        return ERROR;
    }
    
    return NO_ERROR;
}


int close_main_pipe(int fd) {

    if (close(fd) == ERROR) {
        perror("[error] could not close main pipe.");
        return ERROR;
    }
    
    return NO_ERROR;
}