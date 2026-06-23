#ifndef MAIN_PIPE_H
#define MAIN_PIPE_H

// Headers utilizados
#include "config.h"

/**
 * @brief Caminho para o `pipe principal`.
 */
#define MAIN_PIPE "tmp/main_pipe"

/**
 * @brief `Cria e abre o pipe principal` do controlador.
 * @param flags `Flags de abertura` do pipe.
 * @return `File descriptor do pipe principal` ou `ERROR` em caso de erro.
 */
int create_main_pipe(int flags);

/**
 * @brief `Abre o pipe principal` do controlador.
 * @param flags `Flags de abertura` do pipe.
 * @return `File descriptor do pipe principal` ou `ERROR` em caso de erro.
 */
int open_main_pipe(int flags);

/**
 * @brief `Elimina e fecha o pipe principal` do controlador.
 * @param fd `File descriptor` do pipe principal.
 * @return Indicador de `erro`.
 */
int destroy_main_pipe(int fd);

/**
 * @brief `Fecha o pipe principal` do controlador.
 * @param fd `File descriptor` do pipe principal.
 * @return Indicador de `erro`.
 */
int close_main_pipe(int fd);

#endif