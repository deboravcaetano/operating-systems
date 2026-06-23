#include "controller/communication.h"
#include "controller/execute.h"
#include "pipes/private_pipe.h"

static int handle_status_aux(CtrInfo *ci, Msg *msg, int private_fd) {

    int nexecuting = 0, npending = 0;
    CmdHeader *executing = NULL, *pending = NULL;

    ci->scheduler.get_status(&ci->scheduler, &nexecuting, &executing, &npending,
                             &pending);

    ssize_t executing_size = nexecuting * sizeof(CmdHeader);
    ssize_t pending_size = npending * sizeof(CmdHeader);
    ssize_t size = executing_size + pending_size + 2 * sizeof(int);
    void *status = malloc(size);

    if (status == NULL) {
        free(executing);
        free(pending);
        return ERROR;
    }

    void *current = status;

    memcpy(status, &nexecuting, sizeof(int));
    current += sizeof(int);

    if (nexecuting) {
        memcpy(current, executing, executing_size);
        current += executing_size;
    }

    memcpy(current, &npending, sizeof(int));
    current += sizeof(int);

    if (npending)
        memcpy(current, pending, pending_size);

    int ret = (write(private_fd, status, size) != size) ? ERROR : NO_ERROR;

    free(executing);
    free(pending);
    free(status);
    return ret;
}

int handle_status(CtrInfo *ci, Msg *msg, bool can_be_processed) {

    if (reply(msg->msg_header.pid, can_be_processed) == ERROR)
        return ERROR;

    if (!can_be_processed)
        return NO_ERROR;

    pid_t pid = fork();
    if (pid == ERROR)
        return ERROR;

    if (pid > 0)
        return NO_ERROR;

    int private_fd = open_private_pipe(msg->msg_header.pid, O_WRONLY);
    if (private_fd == ERROR) {
        unload_controller_info(ci, false);
        _exit(EXIT_FAILURE);
    }

    int ret = handle_status_aux(ci, msg, private_fd);
    close_private_pipe(msg->msg_header.pid, private_fd);

    unload_controller_info(ci, false);
    _exit(ret == ERROR ? EXIT_FAILURE : EXIT_SUCCESS);
}
