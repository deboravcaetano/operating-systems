#ifndef CONTROLLER_COMMUNICATION_H
#define CONTROLLER_COMMUNICATION_H

// Headers utilizados
#include "config.h"

/**
 * @brief `Realiza o reply` a um runner.
 * @param pid `Pid` do runner.
 * @param approve Se foi ou não `aprovada` a mensagem.
 * @return Indicador de `erro`.
 */
int reply(pid_t pid, bool response);

#endif