#include "runner/process_message.h"

static int process_status_aux(int private_fd) {

    int n;

    if (read(private_fd, &n, sizeof(int)) != sizeof(int)) return ERROR;
    if (write(STDOUT_FILENO, "---\nExecuting\n", 14) == ERROR) return ERROR;

    if (n) {
        CmdHeader ids[n];
        if (read(private_fd, &ids, n * sizeof(CmdHeader)) != n * sizeof(CmdHeader)) return ERROR;
        for (int i = 0; i < n; i++) {
            char buf[BUF_SIZE_LARGE];
            sprintf(buf, "user-id %d - command-id %d\n", ids[i].user_id, ids[i].cmd_id);
            if (write(STDOUT_FILENO, buf, strlen(buf)) == ERROR) return ERROR;
        }
    }

    if (read(private_fd, &n, sizeof(int)) != sizeof(int)) return ERROR;
    if (write(STDOUT_FILENO, "---\nScheduled\n", 14) == ERROR) return ERROR;

    if (n) {
        CmdHeader ids[n];
        if (read(private_fd, &ids, n * sizeof(CmdHeader)) != n * sizeof(CmdHeader)) return ERROR;
        for (int i = 0; i < n; i++) {
            char buf[BUF_SIZE_LARGE];
            sprintf(buf, "user-id %d - command-id %d\n", ids[i].user_id, ids[i].cmd_id);
            if (write(STDOUT_FILENO, buf, strlen(buf)) == ERROR) return ERROR;
        }
    }

    return NO_ERROR;
}


int process_status(RunnerInfo *ri) {

    if (process_status_aux(ri->private_fd) == ERROR) {
        perror("[runner] could not get controller status.");
        return ERROR;
    }

    return NO_ERROR;
}