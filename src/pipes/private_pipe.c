#include "pipes/private_pipe.h"

int create_private_pipe(pid_t pid, int flags) {

    char path[BUF_SIZE_LARGE];
    sprintf(path, PRIVATE_PIPE, pid);

    unlink(path);

    if (mkfifo(path, 0666) == ERROR) {
        sprintf(path, "[error] could not create private pipe for %d.", (int) pid);
        perror(path);
        return ERROR;
    }

    return open_private_pipe(pid, flags);
}


int open_private_pipe(pid_t pid, int flags) {

    char path[BUF_SIZE_LARGE];
    sprintf(path, PRIVATE_PIPE, pid);

    int fd = open(path, flags);

    if (fd == ERROR) {
        sprintf(path, "[error] could not open private pipe for %d.", (int) pid);
        perror(path);
        return ERROR;
    }

    return fd;
}


int destroy_private_pipe(pid_t pid, int fd) {

    char path[BUF_SIZE_LARGE];
    sprintf(path, PRIVATE_PIPE, pid);

    if (close_private_pipe(pid, fd) == ERROR) return ERROR;

    if (unlink(path) == ERROR) {
        sprintf(path, "[error] could not eliminate private pipe link for %d.", (int) pid);
        perror(path);
        return ERROR;
    }

    return NO_ERROR;
}


int close_private_pipe(pid_t pid, int fd) {

    if (close(fd) == ERROR) {
        char buffer[BUF_SIZE_LARGE];
        sprintf(buffer, "[error] could not close private pipe for %d.", (int) pid);
        perror(buffer);
        return ERROR;
    }

    return NO_ERROR;
}