#include "controller/policy/round-robin.h"
#include "controller/policy/fcfs.h"
#include "utils/utility.h"

/**
 * @brief `Wrapper` da função de limpeza de queues.
 */
static void cleanup_queue_wrapper(void *q) {
    g_queue_free_full(q, free);
}


void round_robin_destroy_scheduler(struct scheduler *s) {

    g_queue_free_full(s->pending, cleanup_queue_wrapper);

    g_queue_free_full(s->executing, free);

    g_hash_table_destroy(s->helper);
}


bool round_robin_has_cmds_pending(struct scheduler *s) {
    return !g_queue_is_empty(s->pending);
}


bool round_robin_has_cmds_executing(struct scheduler *s) {
    return !g_queue_is_empty(s->executing);
}


bool round_robin_has_executing_slots(struct scheduler *s) {
    return g_queue_get_length(s->executing) < s->max_parallel;
}


Msg *round_robin_remove_cmd(struct scheduler *s, int cmd_id) {
    return fcfs_remove_cmd(s, cmd_id);
}


void round_robin_add_to_pending(struct scheduler *s, Msg *msg) {

    GQueue *q = g_hash_table_lookup(s->helper, GINT_TO_POINTER(msg->cmd_header.user_id));

    if (q == NULL) {

        q = g_queue_new();

        g_queue_push_tail(s->pending, q);

        g_hash_table_insert(s->helper, GINT_TO_POINTER(msg->cmd_header.user_id), q);
    }

    g_queue_push_tail(q, create_copy_message(*msg));
}


Msg *round_robin_schedule_next(struct scheduler *s) {

    GQueue *q = g_queue_pop_head(s->pending);

    Msg *msg = g_queue_pop_head(q);

    if (g_queue_is_empty(q)) {

        g_hash_table_remove(s->helper, GINT_TO_POINTER(msg->cmd_header.user_id));

        g_queue_free(q);

    } else g_queue_push_tail(s->pending, q);

    g_queue_push_tail(s->executing, msg);

    return msg;
}


void round_robin_get_status(struct scheduler *s, int *nexecuting, CmdHeader **executing_headers, int *npending, CmdHeader **pending_headers) {

    GQueue *exec = s->executing, *pend = s->pending;

    GList *ls[pend->length], *l = pend->head;

    for (int i = 0; l; l = l->next) {

        ls[i++] = ((GQueue*) l->data)->head;

        *npending += g_queue_get_length(l->data);
    }

    *nexecuting = g_queue_get_length(exec);

    *executing_headers = g_queue_is_empty(exec) ? NULL : malloc(*nexecuting * sizeof(CmdHeader));
    if (*nexecuting > 0 && *executing_headers == NULL) handle_error("malloc");

    *pending_headers = g_queue_is_empty(pend) ? NULL : malloc(*npending * sizeof(CmdHeader));
    if (*npending > 0 && *pending_headers == NULL) handle_error("malloc");

    GList *exec_node = exec->head;

    for (int i = 0; i < *nexecuting; i++) {
        Msg *msg = exec_node->data;
        (*executing_headers)[i] = msg->cmd_header;
        exec_node = exec_node->next;
    }

    int i = 0;

    while (i < *npending) {

        for (int j = 0; j < pend->length; j++) {

            if (ls[j] == NULL) continue;

            (*pending_headers)[i++] = ((Msg*) ls[j]->data)->cmd_header;

            ls[j] = ls[j]->next;
        }
    }
}


void round_robin_load_scheduler(Scheduler *s) {

    s->pending = g_queue_new();

    s->executing = g_queue_new();

    s->helper = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, NULL);

    s->destroy_scheduler = round_robin_destroy_scheduler;
    s->has_cmds_pending = round_robin_has_cmds_pending;
    s->has_cmds_executing = round_robin_has_cmds_executing;
    s->has_executing_slots = round_robin_has_executing_slots;
    s->remove_cmd = round_robin_remove_cmd;
    s->add_to_pending = round_robin_add_to_pending;
    s->schedule_next = round_robin_schedule_next;
    s->get_status = round_robin_get_status;
}
