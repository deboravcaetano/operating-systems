#include "controller/execute.h"
#include "controller/communication.h"
#include "controller/log.h"

int handle_request(CtrInfo *ci, Msg *msg, bool can_be_processed) {

    if (!can_be_processed) return reply(msg->msg_header.pid, false) == ERROR ? ERROR : NO_ERROR;

    gettimeofday(&msg->cmd_header.submitted, NULL);

    if (register_in_log(ci->header.log_fd, *msg, LOG_SUBMITTED)) return ERROR;

    ci->scheduler.add_to_pending(&ci->scheduler, msg);

    if (try_schedule_next(&ci->scheduler, ci->header.log_fd)) {
        perror("[controller] could not schedule the request.");
        return ERROR;
    }

    return NO_ERROR;
}
