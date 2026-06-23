#include "runner/process_message.h"
#include "runner/communication.h"

int process_shutdown(RunnerInfo *ri) {

    int got_permission;

    if (write(STDOUT_FILENO, "[runner] waiting for controller to shutdown...\n", 47) == ERROR) return ERROR;

    if ((got_permission = got_controller_permission(ri->private_fd)) == ERROR) return ERROR;

    if (!got_permission) return write(STDOUT_FILENO, "[runner] did not get permission to shutdown the controller.\n", 60) == ERROR ? ERROR : NO_ERROR;

    if (write(STDOUT_FILENO, "[runner] controller exited.\n", 28) == ERROR) return ERROR;

    return NO_ERROR;
}