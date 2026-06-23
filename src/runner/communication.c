#include "runner/communication.h"
#include "utils/utility.h"

int send_message(RunnerInfo *ri) {

    Msg *msg = &ri->msg;

    if (write(ri->main_fd, msg, offsetof(Msg, cmd_header.submitted)) != offsetof(Msg, cmd_header.submitted)) {
        perror("[runner] could not write to main pipe.");
        return ERROR;
    }

    if (msg->msg_header.type == MSG_REQUEST) {
        char message[BUF_SIZE_LARGE];
        sprintf(message, "[runner] command %d submitted...\n", ri->msg.cmd_header.cmd_id);
        if (write(STDOUT_FILENO, message, strlen(message)) == ERROR) return ERROR;
    } else if (ri->msg.msg_header.type == MSG_SHUTDOWN) {
        if (write(STDOUT_FILENO, "[runner] sent shutdown notification.\n", 37) == ERROR) return ERROR;
    }

    return NO_ERROR;
}


int got_controller_permission(int private_fd) {

    bool response = false;

    if (read(private_fd, &response, sizeof(bool)) != sizeof(bool)) {
        perror("[runner] could not read the response.");
        return ERROR;
    }

    return response;
}
