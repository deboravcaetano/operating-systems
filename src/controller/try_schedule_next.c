#include "controller/scheduler.h"
#include "controller/communication.h"
#include "controller/log.h"

int try_schedule_next(Scheduler *s, int log_fd) {

    while (s->has_executing_slots(s) && s->has_cmds_pending(s)) {

        Msg *msg = s->schedule_next(s);

        gettimeofday(&msg->cmd_header.started, NULL);

        if (register_in_log(log_fd, *msg, LOG_STARTED)) return ERROR;

        if (reply(msg->msg_header.pid, true)) return ERROR;
    }

    return NO_ERROR;
}
