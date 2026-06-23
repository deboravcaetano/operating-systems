#include "runner/process_message.h"
#include "runner/communication.h"

int process_message(RunnerInfo *ri) {

    int got_permission, error;

    if (send_message(ri)) return ERROR;

    if ((got_permission = got_controller_permission(ri->private_fd)) == ERROR) return ERROR;

    if (!got_permission) return (write(STDOUT_FILENO, "[runner] did not get permission to process the message.\n", 56) == ERROR) ? ERROR : NO_ERROR;

    switch (ri->msg.msg_header.type) {
        case MSG_REQUEST: error = process_request(ri); break;
        case MSG_STATUS: error = process_status(ri); break;
        case MSG_SHUTDOWN: error = process_shutdown(ri); break;
        default: fprintf(stderr, "[runner] invalid message type.\n"); error = ERROR; break;
    }

    return error;
}
