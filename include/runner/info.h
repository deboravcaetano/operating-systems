#ifndef RUNNER_INFO_H
#define RUNNER_INFO_H

// Headers utilizados
#include "config.h"

/**
 * @brief Estrutura para armazenar a informação `de um comando`.
 */
typedef struct {
    int argc;
    char args[BUF_SIZE_LARGE];
} Cmd;

/**
 * @brief Estrutura para armazenar a `informação de um runner`.
 */
typedef struct {
    Msg msg;
    Cmd cmd;
    int main_fd;
    int private_fd;
} RunnerInfo;

/**
 * @brief `Carrega a informação de um runner` a partir dos seus argumentos.
 * @param ri `Ponteiro` para a `informação sobre o runner`.
 * @param argc `Número de argumentos` do runner.
 * @param argv `Argumentos` do runner.
 * @return Indicador de `erro`.
 */
int load_runner_info(RunnerInfo *ri, int argc, char *argv[]);

/**
 * @brief `Descarrega a informação de um runner`.
 * @param ri `Ponteiro` para a `informação sobre o runner`.
 * @param destroy_pipe Se é para `eliminar o pipe privado`.
 * @return Indicador de `erro`.
 */
int unload_runner_info(RunnerInfo *ri, bool destroy_pipe);

#endif