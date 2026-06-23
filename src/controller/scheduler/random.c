#include "controller/policy/random.h"
#include "controller/policy/fcfs.h"
#include "utils/utility.h"

void random_destroy_scheduler(struct scheduler *s) {
    
    g_array_free(s->pending, TRUE);

    g_queue_free_full(s->executing, free);
}


bool random_has_cmds_pending(struct scheduler *s) {
    return ((GArray*) s->pending)->len > 0;
}


bool random_has_cmds_executing(struct scheduler *s) {
    return fcfs_has_cmds_executing(s);
}


bool random_has_executing_slots(struct scheduler *s) {
    return fcfs_has_executing_slots(s);
}


Msg *random_remove_cmd(struct scheduler *s, int cmd_id) {
    return fcfs_remove_cmd(s, cmd_id);
}


void random_add_to_pending(struct scheduler *s, Msg *msg) {
    g_array_append_val(s->pending, *msg);
}


Msg *random_schedule_next(struct scheduler *s) {

    GArray *pending = s->pending;

    int index = rand() % pending->len;

    Msg *msg = create_copy_message(g_array_index(pending, Msg, index));

    g_array_remove_index_fast(pending, index);

    g_queue_push_tail(s->executing, msg);

    return msg;
}


void random_get_status(struct scheduler *s, int *nexecuting, CmdHeader **executing_headers, int *npending, CmdHeader **pending_headers) {
    
    GQueue *exec = s->executing;
    GArray *pend = s->pending;

    *nexecuting = g_queue_get_length(exec);
    *npending = pend->len;

    *executing_headers = g_queue_is_empty(exec) ? NULL : malloc(*nexecuting * sizeof(CmdHeader));
    if (*nexecuting > 0 && *executing_headers == NULL) handle_error("malloc");

    *pending_headers = pend->len == 0 ? NULL : malloc(*npending * sizeof(CmdHeader));
    if (*npending > 0 && *pending_headers == NULL) handle_error("malloc");

    GList *exec_node = exec->head;

    for (int i = 0; i < *nexecuting; i++) {
        Msg *msg = exec_node->data;
        (*executing_headers)[i] = msg->cmd_header;
        exec_node = exec_node->next;
    }

    for (int i = 0; i < *npending; i++) (*pending_headers)[i] = g_array_index(pend, Msg, i).cmd_header;
}


void random_load_scheduler(Scheduler *s) {

    srand(time(NULL));

    s->pending = g_array_new(FALSE, FALSE, sizeof(Msg));

    s->executing = g_queue_new();

    s->helper = NULL;

    s->destroy_scheduler = random_destroy_scheduler;
    s->has_cmds_pending = random_has_cmds_pending;
    s->has_cmds_executing = random_has_cmds_executing;
    s->has_executing_slots = random_has_executing_slots;
    s->remove_cmd = random_remove_cmd;
    s->add_to_pending = random_add_to_pending;
    s->schedule_next = random_schedule_next;
    s->get_status = random_get_status;
}
