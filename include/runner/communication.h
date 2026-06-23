#ifndef RUNNER_COMMUNICATION_H
#define RUNNER_COMMUNICATION_H

// Headers utilizados
#include "runner/info.h"

/**
 * @brief `Envia uma mensagem` ao controlador.
 * @param ri `Ponteiro` para a `informação sobre o runner`.
 * @return Indicador de `erro`.
 */
int send_message(RunnerInfo *ri);

/**
 * @brief `Aguarda pela permissão do controlador` para executar um runner.
 * @param private_fd File descriptor do `pipe privado` do runner.
 * @return `true` se foi dada permissão, `false` se não foi dada permissão, `ERROR` caso ocorra um erro.
 */
int got_controller_permission(int private_fd);

#endif