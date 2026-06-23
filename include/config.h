#ifndef CONFIG_H
#define CONFIG_H

// Bibliotecas utilizadas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <stdbool.h>
#include <signal.h>
#include <sys/time.h>
#include <time.h>
#include <stdarg.h>
#include <strings.h>
#include <errno.h>
#include <glib.h>

/**
 * @brief Valor de retorno quando `ocorre um erro`.
 */
#define ERROR -1

/**
 * @brief Valor de retorno quando `não ocorre um erro`.
 */
#define NO_ERROR 0

/**
 * @brief Enumeração de `tamanhos de buffer`.
 */
typedef enum {
    BUF_SIZE_SMALL = 64,
    BUF_SIZE_MEDIUM = 256,
    BUF_SIZE_LARGE = 1024,
    BUF_SIZE_MAX = 4096
} BufSize;

/**
 * @brief Enumeração dos `tipos de mensagem`.
 */
typedef enum {
    MSG_REQUEST = 0,
    MSG_STATUS = 1,
    MSG_SHUTDOWN = 2,
    MSG_NOTIFY_END = 3
} MsgType;

/**
 * @brief Estrutura para armazenar o `header de uma mensagem`.
 */
typedef struct {
    MsgType type;
    pid_t pid;
} MsgHeader;

/**
 * @brief Estrutura para armazenar o `header de um comando`.
 */
typedef struct {
    int user_id;
    int cmd_id;
    struct timeval submitted;
    struct timeval started;
    struct timeval ended;
} CmdHeader;

/**
 * @brief Estrutura para armazenar a `informação de uma mensagem`.
 */
typedef struct {
    MsgHeader msg_header;
    CmdHeader cmd_header;
} Msg;

#endif
