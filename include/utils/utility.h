#ifndef UTILITY_H
#define UTILITY_H

// Headers utilizados
#include "config.h"
#include "runner/info.h"

/**
 * @brief Verifica se uma `string` representa um `número inteiro não negativo`.
 * @param str `String` a verificar.
 * @return `true` se a string representa um número inteiro não negativo, `false` caso contrário.
 */
bool isnumber(const char *str);

/**
 * @brief Indica se uma mensagem `pode ser processada`.
 * @param quit Se já foi realizado o `shutdown` do controlador.
 * @param type `Tipo` da mensagem.
 * @return `true` se a mensagem pode ser processda, `false` caso contrário.
 */
bool can_be_processed(bool quit, MsgType type);

/**
 * @brief `Reconstrói o array de args` a partir do payload.
 * @param cmd `Comando` a carregar.
 * @param args Array de strings a ser preenchido com os argumentos do comando.
 */
void build_args(Cmd *cmd, char *args[]);

/**
 * @brief `Conta o número de segmentos` divididos por '|'.
 * @param args Array de strings com os argumentos do comando.
 * @param argc Número de argumentos.
 * @return Número de segmentos.
 */
int count_segments(char *args[], int argc);

/**
 * @brief `Parseia um segmento`, separa redirects e devolve o próximo seg_start.
 * @param args Array de strings com os `argumentos do comando`.
 * @param seg_start `Índice do início do segmento` a ser parseado.
 * @param seg_args Array de strings a ser preenchido com os `argumentos do segmento`.
 * @param fd_in Ponteiro para o `descritor de ficheiro` de input do segmento.
 * @param fd_out Ponteiro para o `descritor de ficheiro` de output do segmento.
 * @param fd_err Ponteiro para o `descritor de ficheiro` de error do segmento.
 * @return `Índice do início do próximo segmento` ou `ERROR` em caso de erro.
 */
int parse_segment(char *args[], int seg_start, char *seg_args[], int *fd_in, int *fd_out, int *fd_err);

/**
 * @brief `Imprime o erro` e termina o processo.
 * @param msg `Mensagem` de erro.
 */
void handle_error(const char *msg);

/**
 * @brief `Cria uma cópia` de uma mensagem.
 * @param m `Mensagem` a copiar.
 * @return `Mensagem criada`.
 */
Msg *create_copy_message(Msg m);

#endif