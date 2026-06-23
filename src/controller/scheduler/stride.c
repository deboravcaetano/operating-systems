#include "controller/policy/stride.h"
#include "controller/policy/fcfs.h"
#include "utils/utility.h"

/**
 * @brief Estrutura que `representa um utilizador` no STRIDE.
 */
typedef struct {
    int user_id;
    int pass;
    GQueue *q;
} StrideUser;

/**
 * @brief `Liberta a memória` de um StrideUser.
 */
static void free_stride_user(gpointer data) {
    StrideUser *u = data;
    g_queue_free_full(u->q, free);
    free(u);
}

/**
 * @brief Compara dois utilizadores `com base no pass`.
 * @param u1_ptr `Ponteiro` para o `primeiro utilizador`.
 * @param u2_ptr `Ponteiro` para o `segundo utilizador`.
 * @param user_data `Hash-table` dos utilizadores.
 * @return Negativo se o primeiro for menor, nulo se forem iguais e positivo se o primeiro for maior.
 */
static int compare_users(gconstpointer u1_ptr, gconstpointer u2_ptr, gpointer user_data) {

    const StrideUser *u1 = u1_ptr;
    const StrideUser *u2 = u2_ptr;

    if (u1->pass != u2->pass) return u1->pass - u2->pass;

    return u1->user_id - u2->user_id;
}


static double time_diff_us(struct timeval end, struct timeval start) {
    return (end.tv_sec - start.tv_sec) * 1000000.0 + (end.tv_usec - start.tv_usec);
}

/**
 * @brief Estrutura auxiliar `para o get_status`.
 */
typedef struct {
    CmdHeader *headers;
    int index;
} StatusData;

/**
 * @brief Função auxiliar `para o get_status`.
 */
static gboolean collect_pending_headers(gpointer key, gpointer value, gpointer data) {
    StatusData *d = data;
    StrideUser *u = key;
    for (GList *l = u->q->head; l; l = l->next)
        d->headers[d->index++] = ((Msg*) l->data)->cmd_header;
    return false;
}

/**
 * @brief Função auxiliar para contar o total de comandos pendentes.
 */
static void count_pending(gpointer key, gpointer value, gpointer data) {
    StrideUser *u = value;
    int *total = data;
    *total += g_queue_get_length(u->q);
}


void stride_destroy_scheduler(struct scheduler *s) {

    g_tree_destroy(s->pending);

    g_queue_free_full(s->executing, free);

    g_hash_table_destroy(s->helper);
}


bool stride_has_cmds_pending(struct scheduler *s) {
    return g_tree_nnodes(s->pending) > 0;
}


bool stride_has_cmds_executing(struct scheduler *s) {
    return fcfs_has_cmds_executing(s);
}


bool stride_has_executing_slots(struct scheduler *s) {
    return fcfs_has_executing_slots(s);
}


Msg *stride_remove_cmd(struct scheduler *s, int cmd_id) {

    for (GList *l = ((GQueue*) s->executing)->head; l; l = l->next) {

        Msg *msg = l->data;

        if (msg->cmd_header.cmd_id == cmd_id) {

            int user_id = msg->cmd_header.user_id;

            gettimeofday(&msg->cmd_header.ended, NULL);

            g_queue_delete_link(s->executing, l);

            StrideUser *u = g_hash_table_lookup(s->helper, GINT_TO_POINTER(user_id));

            gboolean was_in_tree = g_tree_steal(s->pending, u);

            u->pass += time_diff_us(msg->cmd_header.ended, msg->cmd_header.started) / 1000.0;

            if (was_in_tree || !g_queue_is_empty(u->q))
                g_tree_insert(s->pending, u, u);

            return msg;
        }
    }

    return NULL;
}


void stride_add_to_pending(struct scheduler *s, Msg *msg) {

    int user_id = msg->cmd_header.user_id;

    StrideUser *u = g_hash_table_lookup(s->helper, GINT_TO_POINTER(user_id));

    if (u == NULL) {
        u = malloc(sizeof(StrideUser));
        if (u == NULL) handle_error("malloc");
        u->user_id = user_id;
        u->pass = 0;
        u->q = g_queue_new();
        g_hash_table_insert(s->helper, GINT_TO_POINTER(user_id), u);
    }

    g_queue_push_tail(u->q, create_copy_message(*msg));

    g_tree_insert(s->pending, u, u);
}


Msg *stride_schedule_next(struct scheduler *s) {
    
    StrideUser *u = g_tree_node_key(g_tree_node_first(s->pending));
    
    g_tree_steal(s->pending, u);

    Msg *msg = g_queue_pop_head(u->q);
    g_queue_push_tail(s->executing, msg);

    u->pass += 1000;

    if (!g_queue_is_empty(u->q)) {
        g_tree_insert(s->pending, u, u);
    }

    return msg;
}


void stride_get_status(struct scheduler *s, int *nexecuting, CmdHeader **executing_headers, int *npending, CmdHeader **pending_headers) {
    
    GQueue *exec = s->executing;

    *nexecuting = g_queue_get_length(exec);
    g_hash_table_foreach(s->helper, count_pending, npending);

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

    if (*npending > 0) {

        StatusData data = {.headers = *pending_headers, .index = 0};

        g_tree_foreach(s->pending, collect_pending_headers, &data);
    }
}


void stride_load_scheduler(Scheduler *s) {

    s->executing = g_queue_new();

    s->helper = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, free_stride_user);

    s->pending = g_tree_new_full(compare_users, s->helper, NULL, NULL);

    s->destroy_scheduler = stride_destroy_scheduler;
    s->has_cmds_pending = stride_has_cmds_pending;
    s->has_cmds_executing = stride_has_cmds_executing;
    s->has_executing_slots = stride_has_executing_slots;
    s->remove_cmd = stride_remove_cmd;
    s->add_to_pending = stride_add_to_pending;
    s->schedule_next = stride_schedule_next;
    s->get_status = stride_get_status;
}
