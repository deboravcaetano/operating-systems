#ifndef CONTROLLER_EXECUTE_H
#define CONTROLLER_EXECUTE_H

// Headers utilizados
#include "controller/info.h"

/**
 * @brief `Executa o controlador`.
 * @param ci `Informação sobre o controlador` a rodar.
 * @param main_fd File descriptor do `pipe principal`.
 */
int execute_controller(CtrInfo *ci);

/**
 * @brief Gere uma `mensagem de request`.
 * @param ci `Informação sobre o controlador`.
 * @param msg `Mensagem` recebida.
 * @param can_be_processed Se a mensagem `pode ou não ser processada`.
 * @return Indicador de `erro`.
 */
int handle_request(CtrInfo *ci, Msg *msg, bool can_be_processed);

/**
 * @brief Gere uma `mensagem de status`.
 * @param ci `Informação sobre o controlador`.
 * @param msg `Mensagem` recebida.
 * @param can_be_processed Se a mensagem `pode ou não ser processada`.
 * @return Indicador de `erro`.
 */
int handle_status(CtrInfo *ci, Msg *msg, bool can_be_processed);

/**
 * @brief Gere uma `mensagem de shutdown`.
 * @param ci `Informação sobre o controlador`.
 * @param msg `Mensagem` recebida.
 * @param can_be_processed Se a mensagem `pode ou não ser processada`.
 * @return Indicador de `erro`.
 */
int handle_shutdown(CtrInfo *ci, Msg *msg, bool can_be_processed);

/**
 * @brief Gere uma `mensagem de notify_end`.
 * @param ci `Informação sobre o controlador`.
 * @param msg `Mensagem` recebida.
 * @param can_be_processed Se a mensagem `pode ou não ser processada`.
 * @return Indicador de `erro`.
 */
int handle_notify_end(CtrInfo *ci, Msg *msg, bool can_be_processed);

#endif