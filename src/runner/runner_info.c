#include "runner/info.h"
#include "pipes/main_pipe.h"
#include "pipes/private_pipe.h"
#include "utils/utility.h"

static int load_msg_header(MsgHeader *header, const char *option) {

    if (strcmp(option, "-e") == 0) {
        header->type = MSG_REQUEST;
    } else if (strcmp(option, "-c") == 0) {
        header->type = MSG_STATUS;
    } else if (strcmp(option, "-s") == 0) {
        header->type = MSG_SHUTDOWN;
    } else {
        fprintf(stderr, "Invalid option: %s\n", option);
        return ERROR;
    }

    header->pid = getpid();

    return NO_ERROR;
}


static int load_msg_cmd(CmdHeader *header, Cmd *cmd, int argc, char *argv[]) {

    if (argc < 4) {
        fprintf(stderr, "Usage: %s -e <user-id> <command> [args...]\n", argv[0]);
        return ERROR;
    }

    if (!isnumber(argv[2])) {
        fprintf(stderr, "The user-id must be a non-negative integer\n");
        return ERROR;
    }

    header->user_id = atoi(argv[2]);
    header->cmd_id = getpid();

    for (int offset = cmd->argc = 0, i = 3; argv[i]; i++) {

        if (argc == 4) {
    
            char *tok = strtok(argv[i], " ");

            while (tok) {

                int len = strlen(tok);

                if (len + offset + 1 > BUF_SIZE_LARGE) {
                    fprintf(stderr, "Input is too large\n");
                    return ERROR;
                }

                strcpy(cmd->args + offset, tok);

                offset += len + 1;

                cmd->argc++;

                tok = strtok(NULL, " ");
            }
        }

        else {
            
            int len = strlen(argv[i]);

            if (len + offset + 1 > BUF_SIZE_LARGE) {
                fprintf(stderr, "Input is too large\n");
                    return ERROR;
            }

            strcpy(cmd->args + offset, argv[i]);

            offset += 1 + len;

            cmd->argc++;
        }
    }

    return NO_ERROR;
}


int load_runner_info(RunnerInfo *ri, int argc, char *argv[]) {

    *ri = (RunnerInfo) {.main_fd = ERROR, .private_fd = ERROR};

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <option> <args>\n", argv[0]);
        return ERROR;
    }

    if (load_msg_header(&ri->msg.msg_header, argv[1])) return ERROR;

    if (ri->msg.msg_header.type == MSG_REQUEST && load_msg_cmd(&ri->msg.cmd_header, &ri->cmd, argc, argv)) return ERROR;

    if ((ri->main_fd = open_main_pipe(O_WRONLY)) == ERROR) return ERROR;

    if ((ri->private_fd = create_private_pipe(ri->msg.msg_header.pid, O_RDWR)) == ERROR) return ERROR;

    return NO_ERROR;
}


int unload_runner_info(RunnerInfo *ri, bool destroy_pipe) {

    if (ri->main_fd != ERROR && close_main_pipe(ri->main_fd) == ERROR) return ERROR;

    if (destroy_pipe && ri->private_fd != ERROR && destroy_private_pipe(ri->msg.msg_header.pid, ri->private_fd) == ERROR) return ERROR;
    if (!destroy_pipe && ri->private_fd != ERROR && close_private_pipe(ri->msg.msg_header.pid, ri->private_fd) == ERROR) return ERROR;

    return NO_ERROR;
}