#ifndef PRIVATE_PIPE_H
#define PRIVATE_PIPE_H

// Headers utilizados
#include "config.h"

/**
 * @brief Caminho para um `pipe privado`.
 */
#define PRIVATE_PIPE "tmp/private_pipe_%d"

/**
 * @brief `Cria o pipe privado` de um runner.
 * @param pid `Pid` do runner.
 * @param flags `Flags de abertura` do pipe.
 * @return `File descriptor do pipe privado` ou `ERROR` em caso de erro.
 */
int create_private_pipe(pid_t pid, int flags);

/**
 * @brief `Abre o pipe privado` de um runner.
 * @param pid `Pid` do runner.
 * @param flags `Flags de abertura` do pipe.
 * @return `File descriptor do pipe privado` ou `ERROR` em caso de erro.
 */
int open_private_pipe(pid_t pid, int flags);

/**
 * @brief `Elimina e fecha o pipe privado` de um runner.
 * @param pid `Pid` do runner.
 * @param fd `File descriptor` do pipe privado.
 * @return Indicador de `erro`.
 */
int destroy_private_pipe(pid_t pid, int fd);

/**
 * @brief `Fecha o pipe privado` de um runner.
 * @param pid `Pid` do runner.
 * @param fd `File descriptor` do pipe privado.
 * @return Indicador de `erro`.
 */
int close_private_pipe(pid_t pid, int fd);

#endif