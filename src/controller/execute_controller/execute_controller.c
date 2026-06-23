#include "controller/execute.h"
#include "controller/communication.h"
#include "utils/utility.h"

int execute_controller(CtrInfo *ci) {

    ssize_t bytes_read; int error;

    while (!ci->header.quit || ci->scheduler.has_cmds_executing(&ci->scheduler)) {

        Msg msg = {0};

        if ((bytes_read = read(ci->header.main_fd, &msg, offsetof(Msg, cmd_header.submitted))) != offsetof(Msg, cmd_header.submitted)) {
            perror("[controller] could not read the data header.");
            return ERROR;
        }

        bool permission = can_be_processed(ci->header.quit, msg.msg_header.type);

        switch (msg.msg_header.type) {
            case MSG_REQUEST: error = handle_request(ci, &msg, permission); break;
            case MSG_STATUS: error = handle_status(ci, &msg, permission); break;
            case MSG_SHUTDOWN: error = handle_shutdown(ci, &msg, permission); break;
            case MSG_NOTIFY_END: error = handle_notify_end(ci, &msg, permission); break;
            default: fprintf(stderr, "[controller] invalid type of message\n"); error = ERROR; break;
        }

        if (error == ERROR) return ERROR;
    }

    if (ci->header.shutdown_pid == ERROR) {
        fprintf(stderr, "[controller] do not have a pid to shutdown.\n");
        return ERROR;
    }

    if (reply(ci->header.shutdown_pid, true) == ERROR) return ERROR;

    return NO_ERROR;
}
