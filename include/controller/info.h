#ifndef CONTROLLER_INFO_H
#define CONTROLLER_INFO_H

// Headers utilizados
#include "controller/scheduler.h"

/**
 * @brief Estrutura para armazenar o `header de um controlador`.
 */
typedef struct {
    Policy policy;
    bool quit;
    int log_fd;
    pid_t shutdown_pid;
    int main_fd;
} CtrHeader;

/**
 * @brief Estrutura para armazenar a `informação do controlador`.
 */
typedef struct {
    CtrHeader header;
    Scheduler scheduler;
} CtrInfo;

/**
 * @brief `Carrega a informação de um controller` a partir dos seus argumentos.
 * @param ci `Ponteiro` para a `informação sobre o controller`.
 * @param argc `Número de argumentos` do controller.
 * @param argv `Argumentos` do controller.
 * @return Indicador de `erro`.
 */
int load_controller_info(CtrInfo *ci, int argc, char *argv[]);

/**
 * @brief `Descarrega a informação de um controller`.
 * @param ci `Ponteiro` para a `informação sobre o controller`.
 * @param destroy_pipe Se é para `eliminar o pipe principal`.
 * @return Indicador de `erro`.
 */
int unload_controller_info(CtrInfo *ci, bool destroy_pipe);

#endif