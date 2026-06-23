#ifndef RANDOM_H
#define RANDOM_H

// Headers utilizados
#include "config.h"
#include "controller/scheduler.h"

/**
 * @brief `Liberta a memória alocada` para um escalonador `RANDOM`.
 */
void random_destroy_scheduler(struct scheduler *s);

/**
 * @brief Indica se `existem comandos pendentes` para um escalonador `RANDOM`.
 */
bool random_has_cmds_pending(struct scheduler *s);

/**
 * @brief Indica se `existem comandos em execução` para um escalonador `RANDOM`.
 */
bool random_has_cmds_executing(struct scheduler *s);

/**
 * @brief Indica se `existem slots livres` para comandos em execução para um escalonador `RANDOM`.
 */
bool random_has_executing_slots(struct scheduler *s);

/**
 * @brief `Remove um comando` dos comandos em execução para um escalonador `RANDOM`.
 */
Msg *random_remove_cmd(struct scheduler *s, int cmd_id);

/**
 * @brief `Adiciona um comando` aos comandos pendentes para um escalonador `RANDOM`.
 */
void random_add_to_pending(struct scheduler *s, Msg *msg);

/**
 * @brief `Realiza o escalonamento` do próximo comando para um escalonador `RANDOM`.
 */
Msg *random_schedule_next(struct scheduler *s);

/**
 * @brief `Obtém o estado` do controlador para um escalonador `RANDOM`.
 */
void random_get_status(struct scheduler *s, int *nexecuting, CmdHeader **executing_headers, int *npending, CmdHeader **pending_headers);

/**
 * @brief `Cria um escalonador` com a política `RANDOM`.
 * @param s `Ponteiro` para o `escalonador`.
 */
void random_load_scheduler(Scheduler *s);

#endif
