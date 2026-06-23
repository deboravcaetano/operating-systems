#ifndef CONTROLLER_SCHEDULER_H
#define CONTROLLER_SCHEDULER_H

// Headers utilizados
#include "config.h"

/**
 * @brief Enumeração das diferentes `políticas de escalonamento` criadas.
 */
typedef enum {
    POLICY_FCFS,
    POLICY_RANDOM,
    POLICY_STRIDE,
    POLICY_ROUND_ROBIN,
    POLICY_MLFQ
} Policy;

/**
 * @brief Estrutura para gerir o `escalonamento de processos`.
 */
typedef struct scheduler {

    /** @brief `Capacidade máxima` de `executing`. */
    int max_parallel;

    /** @brief Comandos pendentes. */
    void *pending;

    /** @brief Comandos em execução. */
    void *executing;

    /** @brief Estrutura auxiliar opcional. */
    void *helper;

    /** @brief `Liberta a memória alocada` para o escalonador. */
    void (*destroy_scheduler)(struct scheduler *s);

    /** @brief Indica se `existem comandos pendentes`. */
    bool (*has_cmds_pending)(struct scheduler *s);

    /** @brief Indica se `existem comandos em execução`. */
    bool (*has_cmds_executing)(struct scheduler *s);

    /** @brief Indica se `existem slots livres` para comandos em execução. */
    bool (*has_executing_slots)(struct scheduler *s);

    /** @brief `Remove um comando` dos comandos em execução. */
    Msg *(*remove_cmd)(struct scheduler *s, int cmd_id);

    /** @brief `Adiciona um comando` aos comandos pendentes. */
    void (*add_to_pending)(struct scheduler *s, Msg *msg);

    /** @brief `Realiza o escalonamento` do pŕoximo comando. */
    Msg *(*schedule_next)(struct scheduler *s);

    /** @brief `Obtém o estado` do controlador. */
    void (*get_status)(struct scheduler *s, int *nexecuting, CmdHeader **executing_headers, int *npending, CmdHeader **pending_headers);

} Scheduler;

/**
 * @brief Tenta escalonar o `próximo comando` de um escalonador.
 * @param s `Ponteiro` para o `escalonador`.
 * @return `Indicador de erro`.
 */
int try_schedule_next(Scheduler *s, int log_fd);

#endif
