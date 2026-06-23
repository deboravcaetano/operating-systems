#include "controller/info.h"
#include "controller/log.h"
#include "pipes/main_pipe.h"
#include "utils/utility.h"
#include "controller/policy/fcfs.h"
#include "controller/policy/random.h"
#include "controller/policy/stride.h"
#include "controller/policy/round-robin.h"
#include "controller/policy/mlfq.h"

static int load_controller_header(CtrHeader *header, int argc, char *argv[]) {

    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s <parallel-commands> [sched-policy] [policy-parameter]...\n", argv[0]);
        return ERROR;
    }

    if (!isnumber(argv[1]) || atoi(argv[1]) == 0) {
        fprintf(stderr, "[controller] the parallel-commands must be a positive integer\n");
        return ERROR;
    }

    if (argc == 2 || strcasecmp(argv[2], "fcfs") == 0) {
        header->policy = POLICY_FCFS;
    } else if (strcasecmp(argv[2], "random") == 0) {
        header->policy = POLICY_RANDOM;
    } else if (strcasecmp(argv[2], "stride") == 0) {
        header->policy = POLICY_STRIDE;
    } else if (strcasecmp(argv[2], "round-robin") == 0) {
        header->policy = POLICY_ROUND_ROBIN;
    } else if (strcasecmp(argv[2], "mlfq") == 0) {
        header->policy = POLICY_MLFQ;
    } else {
        fprintf(stderr, "[controller] invalid policy: %s (use 'fcfs' or 'random' or 'stride')", argv[2]);
        return ERROR;
    }

    if ((header->main_fd = create_main_pipe(O_RDWR)) == ERROR) return ERROR;

    if ((header->log_fd = open_log(getpid(), argc == 2 ? "fcfs" : argv[2], atoi(argv[1]))) == ERROR) return ERROR;

    return NO_ERROR;
}


int load_controller_info(CtrInfo *ci, int argc, char *argv[]) {

    *ci = (CtrInfo) {.header.shutdown_pid = ERROR, .header.main_fd = ERROR, .header.log_fd = ERROR, .scheduler.destroy_scheduler = NULL};

    if (load_controller_header(&ci->header, argc, argv)) return ERROR;

    ci->scheduler.max_parallel = atoi(argv[1]);

    switch (ci->header.policy) {
        case POLICY_FCFS: fcfs_load_scheduler(&ci->scheduler); break;
        case POLICY_RANDOM: random_load_scheduler(&ci->scheduler); break;
        case POLICY_STRIDE: stride_load_scheduler(&ci->scheduler); break;
        case POLICY_ROUND_ROBIN: round_robin_load_scheduler(&ci->scheduler); break;
        case POLICY_MLFQ: mlfq_load_scheduler(&ci->scheduler); break;
        default: perror("[controller] policy does not exist."); return ERROR;
    }

    printf("[controller] started with %d slot(s) and %s policy\n", ci->scheduler.max_parallel, ci->header.policy == POLICY_FCFS ? "fcfs" : argv[2]);

    return NO_ERROR;
}


int unload_controller_info(CtrInfo *ci, bool destroy_pipe) {

    if (destroy_pipe && ci->header.main_fd != ERROR && destroy_main_pipe(ci->header.main_fd) == ERROR) return ERROR;
    if (!destroy_pipe && ci->header.main_fd != ERROR && close_main_pipe(ci->header.main_fd) == ERROR) return ERROR;

    if (ci->header.log_fd != ERROR && close_log(ci->header.log_fd) == ERROR) return ERROR;

    if (ci->scheduler.destroy_scheduler) ci->scheduler.destroy_scheduler(&ci->scheduler);

    return NO_ERROR;
}