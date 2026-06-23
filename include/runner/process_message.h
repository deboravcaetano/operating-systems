#ifndef RUNNER_PROCESS_MESSAGE_H
#define RUNNER_PROCESS_MESSAGE_H

// Headers utilizados
#include "runner/info.h"

/**
 * @brief `Processa uma mensagem` de um runner.
 * @param ri `Ponteiro` para a `informação sobre o runner`.
 * @return Indicador de `erro`.
 */
int process_message(RunnerInfo *ri);

/**
 * @brief `Processa uma mensagem` do tipo `status`.
 * @param ri `Ponteiro` para a `informação sobre o runner`.
 * @return Indicador de `erro`.
 */
int process_status(RunnerInfo *ri);

/**
 * @brief `Processa uma mensagem` do tipo `shutdown`.
 * @param ri `Ponteiro` para a `informação sobre o runner`.
 * @return Indicador de `erro`.
 */
int process_shutdown(RunnerInfo *ri);

/**
 * @brief `Processa uma mensagem` do tipo `request`.
 * @param ri `Ponteiro` para a `informação sobre o runner`.
 * @return Indicador de `erro`.
 */
int process_request(RunnerInfo *ri);

#endif
