#include "controller/execute.h"
#include "controller/communication.h"

int handle_shutdown(CtrInfo *ci, Msg *msg, bool can_be_processed) {

    if (reply(msg->msg_header.pid, can_be_processed)) return ERROR;

    if (!can_be_processed) return NO_ERROR;

    ci->header.quit = true;

    ci->header.shutdown_pid = msg->msg_header.pid;

    return NO_ERROR;
}