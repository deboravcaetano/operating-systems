#include "controller/policy/mlfq.h"
#include "controller/policy/fcfs.h"
#include "utils/utility.h"

/**
 * @brief `Número de comandos executados` até ao reset.
 */
#define RESET ((NUMBER_LEVELS * (NUMBER_LEVELS + 1)) / 2) * 7

/**
 * @brief `Wrapper` da função de limpeza de queues.
 */
static void cleanup_queue_wrapper(void *q) {
    g_queue_free_full(q, free);
}

/**
 * @brief `Número de comandos executados` desde o último reset.
 */
static int executed = 0;

/**
 * @brief `Determina o índice do próximo nível` a atualizar.
 */
static int next_to_update(Scheduler *s) {
    int exec = executed % ((NUMBER_LEVELS * (NUMBER_LEVELS + 1)) / 2), index = 0;
    for (int i = NUMBER_LEVELS - 1, limit = NUMBER_LEVELS; i > 0 && exec >= limit; limit += i, i--)
        index++;
    GArray *mlfq = s->pending;
    if (!g_queue_is_empty(g_array_index(mlfq, GQueue*, index))) return index;
    for (int i = 0; i < NUMBER_LEVELS - 1; i++)
        if (!g_queue_is_empty(g_array_index(mlfq, GQueue*, i))) return i;
    return NUMBER_LEVELS - 1;
}


void mlfq_destroy_scheduler(struct scheduler *s) {

    GArray *mlfq = s->pending;

    for (int i = 0; i < NUMBER_LEVELS; i++) {
        GQueue *q = g_array_index(mlfq, GQueue*, i);
        g_queue_free_full(q, cleanup_queue_wrapper);
    }

    g_array_free(mlfq, TRUE);

    g_queue_free_full(s->executing, free);

    g_hash_table_destroy(s->helper);
}


bool mlfq_has_cmds_pending(struct scheduler *s) {
    return g_hash_table_size(s->helper) > 0;
}


bool mlfq_has_cmds_executing(struct scheduler *s) {
    return fcfs_has_cmds_executing(s);
}


bool mlfq_has_executing_slots(struct scheduler *s) {
    return fcfs_has_executing_slots(s);
}


Msg *mlfq_remove_cmd(struct scheduler *s, int cmd_id) {
    return fcfs_remove_cmd(s, cmd_id);
}


void mlfq_add_to_pending(struct scheduler *s, Msg *msg) {

    GQueue *user_queue = g_hash_table_lookup(s->helper, GINT_TO_POINTER(msg->cmd_header.user_id));

    if (user_queue == NULL) {

        user_queue = g_queue_new();

        GQueue *q = g_array_index((GArray *) s->pending, GQueue*, 0);

        g_queue_push_tail(q, user_queue);

        g_hash_table_insert(s->helper, GINT_TO_POINTER(msg->cmd_header.user_id), user_queue);
    }

    g_queue_push_tail(user_queue, create_copy_message(*msg));
}


Msg *mlfq_schedule_next(struct scheduler *s) {

    int level = next_to_update(s);

    GArray *mlfq = s->pending;

    GQueue *q = g_array_index(mlfq, GQueue*, level);

    GQueue *user_queue = g_queue_pop_head(q);

    Msg *msg = g_queue_pop_head(user_queue);

    if (g_queue_is_empty(user_queue)) {

        g_hash_table_remove(s->helper, GINT_TO_POINTER(msg->cmd_header.user_id));

        g_queue_free(user_queue);

    } else {

        if (level != NUMBER_LEVELS - 1) q = g_array_index(mlfq, GQueue*, level + 1);

        g_queue_push_tail(q, user_queue);
    }

    g_queue_push_tail(s->executing, msg);

    executed++;

    if (executed == RESET) {

        executed = 0;

        GQueue *high_priority = g_array_index(mlfq, GQueue*, 0);

        for (int i = 1; i < NUMBER_LEVELS; i++) {

            GQueue *level_queue = g_array_index(mlfq, GQueue*, i);

            if (g_queue_is_empty(level_queue)) continue;

            if (g_queue_is_empty(high_priority)) {
                high_priority->head = level_queue->head;
                high_priority->tail = level_queue->tail;
            } else {
                high_priority->tail->next = level_queue->head;
                level_queue->head->prev = high_priority->tail;
                high_priority->tail = level_queue->tail;
            }

            high_priority->length += level_queue->length;

            level_queue->head = level_queue->tail = NULL;
            level_queue->length = 0;
        }
    }

    return msg;
}


void mlfq_get_status(struct scheduler *s, int *nexecuting, CmdHeader **executing_headers, int *npending, CmdHeader **pending_headers) {

    GQueue *exec = s->executing;
    GArray *mlfq = s->pending;

    for (int i = 0; i < NUMBER_LEVELS; i++) {
        GQueue *q = g_array_index(mlfq, GQueue*, i);
        for (GList *l = q->head; l; l = l->next)
            *npending += g_queue_get_length(l->data);
    }

    *nexecuting = g_queue_get_length(exec);

    *executing_headers = g_queue_is_empty(exec) ? NULL : malloc(*nexecuting * sizeof(CmdHeader));
    if (*nexecuting > 0 && *executing_headers == NULL) handle_error("malloc");

    *pending_headers = *npending == 0 ? NULL : malloc(*npending * sizeof(CmdHeader));
    if (*npending > 0 && *pending_headers == NULL) handle_error("malloc");

    GList *exec_node = exec->head;

    for (int i = 0; i < *nexecuting; i++) {
        Msg *msg = exec_node->data;
        (*executing_headers)[i] = msg->cmd_header;
        exec_node = exec_node->next;
    }

    int j = 0;
    
    for (int i = 0; i < NUMBER_LEVELS; i++) {

        GQueue *q = g_array_index(mlfq, GQueue*, i);

        for (GList *l = q->head; l; l = l->next) {
            
            for (GList *ll = ((GQueue*) (l->data))->head; ll; ll = ll->next) {
                Msg *msg = (Msg*) ll->data;
                (*pending_headers)[j++] = msg->cmd_header;
            }
        }
    }
}


void mlfq_load_scheduler(Scheduler *s) {

    s->pending = g_array_sized_new(FALSE, FALSE, sizeof(GQueue*), NUMBER_LEVELS);

    for (int i = 0; i < NUMBER_LEVELS; i++) {
        GQueue *q = g_queue_new();
        g_array_append_val((GArray*) s->pending, q);
    }

    s->executing = g_queue_new();

    s->helper = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, NULL);

    s->destroy_scheduler = mlfq_destroy_scheduler;
    s->has_cmds_pending = mlfq_has_cmds_pending;
    s->has_cmds_executing = mlfq_has_cmds_executing;
    s->has_executing_slots = mlfq_has_executing_slots;
    s->remove_cmd = mlfq_remove_cmd;
    s->add_to_pending = mlfq_add_to_pending;
    s->schedule_next = mlfq_schedule_next;
    s->get_status = mlfq_get_status;
}
