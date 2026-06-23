#include "controller/communication.h"
#include "pipes/private_pipe.h"

int reply(pid_t pid, bool response) {

    int private_fd = open_private_pipe(pid, O_WRONLY);

    if (private_fd == ERROR) return ERROR;

    if (write(private_fd, &response, sizeof(bool)) != sizeof(bool)) {
        perror("[controller] could not reply to runner.");
        return ERROR;
    }

    if (close(private_fd) == ERROR) {
        perror("[controller] could not close private pipe.");
        return ERROR;
    }

    return NO_ERROR;
}