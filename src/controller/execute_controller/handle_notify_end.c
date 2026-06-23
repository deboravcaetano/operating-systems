#include "controller/execute.h"
#include "controller/log.h"

int handle_notify_end(CtrInfo *ci, Msg *msg, bool can_be_processed) {

    if (!can_be_processed) return NO_ERROR;

    Msg *finished = ci->scheduler.remove_cmd(&ci->scheduler, msg->cmd_header.cmd_id);
    if (finished == NULL) return ERROR;

    gettimeofday(&finished->cmd_header.ended, NULL);

    if (register_in_log(ci->header.log_fd, *finished, LOG_FINISHED)) {
        free(finished);
        return ERROR;
    }

    free(finished);

    if (try_schedule_next(&ci->scheduler, ci->header.log_fd)) {
        perror("[controller] could not schedule the request.");
        return ERROR;
    }

    return NO_ERROR;
}
