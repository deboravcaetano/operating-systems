#ifndef CONTROLLER_LOG_H
#define CONTROLLER_LOG_H

// Headers utilizados
#include "config.h"

/**
 * @brief `Caminho para o log`.
 */
#define LOG "logs/%s_%d_%04d-%02d-%02d_%02d-%02d_%d.log"

/**
 * @brief Enumeração dos `tipos de registo`.
 */
typedef enum {
    LOG_SUBMITTED,
    LOG_STARTED,
    LOG_FINISHED
} LogType;

/**
 * @brief Abre o `ficheiro de log`.
 * @param pid `Pid` do controller.
 * @param policy `Nome da política` utilizada.
 * @param max_parallel Número de comandos que suporta em paralelo.
 * @return `File descritor do log` ou `ERROR` em caso de erro.
 */
int open_log(pid_t pid, const char *policy,int max_parallel);

/**
 * @brief Fecha o `ficheiro de log`.
 * @param log_fd `File descriptor` do log.
 * @return Indicador de `erro`.
 */
int close_log(int log_fd);

/**
 * @brief Regista uma `mensagem no log`.
 * @param log_fd `File descriptor` do log.
 * @param msg `Mensagem` a registar.
 * @param type `Tipo de registo` a efetuar.
 * @return Indicador de `erro`.
 */
int register_in_log(int log_fd, Msg msg, LogType type);

#endif
