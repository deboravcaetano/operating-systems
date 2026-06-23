#include "runner/process_message.h"
#include "runner/communication.h"
#include "utils/utility.h"

static int execute_pipeline(RunnerInfo *ri, char *args[], int n_segments) {

    int pipes[n_segments - 1][2];

    pid_t pids [n_segments];

    for (int i = 0; i < n_segments - 1; i++)
        if (pipe(pipes[i]) == ERROR) return ERROR;

    for (int s = 0, seg_start = 0; s < n_segments; s++) {

        char *seg_args[BUF_SIZE_LARGE];
        int fd_in, fd_out, fd_err;

        seg_start = parse_segment(args, seg_start, seg_args, &fd_in, &fd_out, &fd_err);

        if (seg_start == ERROR) {
            perror("[runner] could not parse the segments.");
            return ERROR;
        }

        pids[s] = fork();

        if (pids[s] == ERROR) return ERROR;

        if (pids[s] == 0) {

            if (unload_runner_info(ri, false) == ERROR) _exit(ERROR);

            if (s > 0) dup2(pipes[s - 1][0], STDIN_FILENO);

            if (s < n_segments - 1) dup2(pipes[s][1], STDOUT_FILENO);

            if (fd_in != -1) dup2(fd_in,  STDIN_FILENO);
            if (fd_out != -1) dup2(fd_out, STDOUT_FILENO);
            if (fd_err != -1) dup2(fd_err, STDERR_FILENO);

            for (int i = 0; i < n_segments - 1; i++) {
                close(pipes[i][0]);
                close(pipes[i][1]);
            }

            execvp(seg_args[0], seg_args);

            perror("[runner] command execution failed.");

            _exit(ERROR);
        }
        
        if (fd_in != -1) close(fd_in);
        if (fd_out != -1) close(fd_out);
        if (fd_err != -1) close(fd_err);
    }

    for (int i = 0; i < n_segments - 1; i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }

    for (int s = 0; s < n_segments; s++)
        waitpid(pids[s], NULL, 0);

    return NO_ERROR;
}


int process_request(RunnerInfo *ri) {

    Msg *msg = &ri->msg;

    Cmd *cmd = &ri->cmd;

    char buf[BUF_SIZE_LARGE];
    sprintf(buf, "[runner] executing command %d...\n", msg->cmd_header.cmd_id);
    if (write(STDOUT_FILENO, buf, strlen(buf)) == ERROR) return ERROR;

    char *args[cmd->argc + 1]; build_args(cmd, args);
    int n_segments = count_segments(args, cmd->argc);

    if (execute_pipeline(ri, args, n_segments) == ERROR) {
        perror("[runner] could not execute the command.");
        return ERROR;
    }

    msg->msg_header.type = MSG_NOTIFY_END;

    if (send_message(ri)) return ERROR;

    sprintf(buf, "[runner] command %d finished.\n", msg->cmd_header.cmd_id);
    if (write(STDOUT_FILENO, buf, strlen(buf)) == ERROR) return ERROR;

    return NO_ERROR;
}
