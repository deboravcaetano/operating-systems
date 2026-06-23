#include "controller/policy/fcfs.h"
#include "utils/utility.h"

void fcfs_destroy_scheduler(struct scheduler *s) {

    g_queue_free_full(s->pending, free);

    g_queue_free_full(s->executing, free);
}


bool fcfs_has_cmds_pending(struct scheduler *s) {
    return !g_queue_is_empty(s->pending);
}


bool fcfs_has_cmds_executing(struct scheduler *s) {
    return !g_queue_is_empty(s->executing);
}


bool fcfs_has_executing_slots(struct scheduler *s) {
    return g_queue_get_length(s->executing) < s->max_parallel;
}


Msg *fcfs_remove_cmd(struct scheduler *s, int cmd_id) {

    for (GList *l = ((GQueue*) s->executing)->head; l; l = l->next) {

        Msg *msg = l->data;

        if (msg->cmd_header.cmd_id == cmd_id) {

            g_queue_delete_link(s->executing, l);

            return msg;
        }
    }

    return NULL;
}


void fcfs_add_to_pending(struct scheduler *s, Msg *msg) {
    g_queue_push_tail(s->pending, create_copy_message(*msg));
}


Msg *fcfs_schedule_next(struct scheduler *s) {

    Msg *msg = g_queue_pop_head(s->pending);

    g_queue_push_tail(s->executing, msg);

    return msg;
}


void fcfs_get_status(struct scheduler *s, int *nexecuting, CmdHeader **executing_headers, int *npending, CmdHeader **pending_headers) {

    GQueue *exec = s->executing, *pend = s->pending;

    *nexecuting = g_queue_get_length(exec);
    *npending = g_queue_get_length(pend);

    *executing_headers = g_queue_is_empty(exec) ? NULL : malloc(*nexecuting * sizeof(CmdHeader));
    if (*nexecuting > 0 && *executing_headers == NULL) handle_error("malloc");

    *pending_headers = g_queue_is_empty(pend) ? NULL : malloc(*npending * sizeof(CmdHeader));
    if (*npending > 0 && *pending_headers == NULL) handle_error("malloc");

    GList *exec_node = exec->head, *pend_node = pend->head;

    for (int i = 0; i < *nexecuting; i++) {
        Msg *msg = exec_node->data;
        (*executing_headers)[i] = msg->cmd_header;
        exec_node = exec_node->next;
    }

    for (int i = 0; i < *npending; i++) {
        Msg *msg = pend_node->data;
        (*pending_headers)[i] = msg->cmd_header;
        pend_node = pend_node->next;
    }
}


void fcfs_load_scheduler(Scheduler *s) {

    s->pending = g_queue_new();

    s->executing = g_queue_new();

    s->helper = NULL;

    s->destroy_scheduler = fcfs_destroy_scheduler;
    s->has_cmds_pending = fcfs_has_cmds_pending;
    s->has_cmds_executing = fcfs_has_cmds_executing;
    s->has_executing_slots = fcfs_has_executing_slots;
    s->remove_cmd = fcfs_remove_cmd;
    s->add_to_pending = fcfs_add_to_pending;
    s->schedule_next = fcfs_schedule_next;
    s->get_status = fcfs_get_status;
}
