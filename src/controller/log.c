#include "controller/log.h"
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int open_log(pid_t pid, const char *policy, int max_parallel) {

    time_t t = time(NULL); 
    struct tm *tm_info = localtime(&t);

    char path[BUF_SIZE_LARGE];
    sprintf(path, LOG, policy, max_parallel,
            tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday,
            tm_info->tm_hour, tm_info->tm_min, pid);

    int fd = open(path, O_WRONLY | O_APPEND | O_CREAT, 0666);

    if (fd == ERROR) {
        perror("[controller] could not open log.");
        return ERROR;
    }

    char buf[BUF_SIZE_LARGE];
    sprintf(buf, "Session started successfully with %s policy at: %04d-%02d-%02d %02d:%02d\n", policy, tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday, tm_info->tm_hour, tm_info->tm_min);

    if (write(fd, buf, strlen(buf)) == ERROR) {
        perror("[controller] could not write initial message in log.");
        return ERROR;
    }

    return fd;
}


int close_log(int log_fd) {

    if (write(log_fd, "Session ended successfully\n", 27) == ERROR) {
        perror("[controller] could not write final message in log.");
        return ERROR;
    }

    if (close(log_fd) == ERROR) {
        perror("[controller] could not close log.");
        return ERROR;
    }

    return NO_ERROR;
}


static double time_diff_us(struct timeval end, struct timeval start) {
    return (end.tv_sec - start.tv_sec) * 1000000.0 + (end.tv_usec - start.tv_usec);
}


int register_in_log(int log_fd, Msg msg, LogType type) {

    char buf[BUF_SIZE_LARGE];
    switch (type) {
        case LOG_SUBMITTED:
            sprintf(buf, "Command submitted: user-id: %d, cmd-id: %d\n", msg.cmd_header.user_id, msg.cmd_header.cmd_id);
            break;
        case LOG_STARTED:
            sprintf(buf, "Command started: user-id: %d, cmd-id: %d\n", msg.cmd_header.user_id, msg.cmd_header.cmd_id);
            break;
        case LOG_FINISHED:
            double response = time_diff_us(msg.cmd_header.started, msg.cmd_header.submitted);
            double turnaround = time_diff_us(msg.cmd_header.ended, msg.cmd_header.submitted);
            double execution = time_diff_us(msg.cmd_header.ended, msg.cmd_header.started);
            sprintf(buf, "Command finished: user-id: %d, cmd-id: %d, response: %.3fms, turnaround: %.3fms, execution: %.3fms\n", msg.cmd_header.user_id, msg.cmd_header.cmd_id, response / 1000.0, turnaround / 1000.0, execution / 1000.0);
            break;
        default:
            return ERROR;
    }

    if (write(log_fd, buf, strlen(buf)) == ERROR) {
        perror("[controller] could not register message in log.");
        return ERROR;
    }

    return NO_ERROR;
}
