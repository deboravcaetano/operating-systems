#include "utils/utility.h"

bool isnumber(const char *str) {

    if (str == NULL)
        return false;

    for (int i = 0; str[i]; i++)
        if (!isdigit(str[i]))
            return false;

    return true;
}

bool can_be_processed(bool quit, MsgType type) {
    if (!quit)
        return true;
    if (type == MSG_REQUEST)
        return false;
    if (type == MSG_STATUS)
        return true;
    if (type == MSG_SHUTDOWN)
        return false;
    if (type == MSG_NOTIFY_END)
        return true;
    return false;
}

void build_args(Cmd *cmd, char *args[]) {
    char *ptr = cmd->args;
    for (int i = 0; i < cmd->argc; i++) {
        args[i] = ptr;
        ptr += strlen(ptr) + 1;
    }
    args[cmd->argc] = NULL;
}

int count_segments(char *args[], int argc) {
    int n = 1;
    for (int i = 0; i < argc; i++)
        if (strcmp(args[i], "|") == 0)
            n++;
    return n;
}

int parse_segment(char *args[], int seg_start, char *seg_args[], int *fd_in,
                  int *fd_out, int *fd_err) {

    int seg_end = seg_start, seg_argc = 0;
    *fd_in = *fd_out = *fd_err = -1;

    while (args[seg_end] != NULL && strcmp(args[seg_end], "|") != 0)
        seg_end++;

    for (int i = seg_start; i < seg_end; i++) {
        if (strcmp(args[i], ">") == 0) {
            if (args[++i] == NULL)
                return ERROR;
            *fd_out = open(args[i], O_WRONLY | O_CREAT | O_TRUNC, 0777);
            if (*fd_out == ERROR)
                return ERROR;
        } else if (strcmp(args[i], "2>") == 0) {
            if (args[++i] == NULL)
                return ERROR;
            *fd_err = open(args[i], O_WRONLY | O_CREAT | O_TRUNC, 0777);
            if (*fd_err == ERROR)
                return ERROR;
        } else if (strcmp(args[i], "<") == 0) {
            if (args[++i] == NULL)
                return ERROR;
            *fd_in = open(args[i], O_RDONLY);
            if (*fd_in == ERROR)
                return ERROR;
        } else
            seg_args[seg_argc++] = args[i];
    }

    seg_args[seg_argc] = NULL;

    return seg_end + 1;
}

void handle_error(const char *msg) {
    perror(msg);
    _exit(EXIT_FAILURE);
}

Msg *create_copy_message(Msg m) {

    Msg *msg = malloc(sizeof(Msg));

    if (msg == NULL)
        handle_error("malloc");

    *msg = m;

    return msg;
}
