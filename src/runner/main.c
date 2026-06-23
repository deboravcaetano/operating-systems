#include "runner/process_message.h"

int main(int argc, char *argv[]) {

    RunnerInfo ri;

    int r = load_runner_info(&ri, argc, argv);

    if (r == NO_ERROR) r = process_message(&ri);

    return (unload_runner_info(&ri, true) == ERROR || r == ERROR) ? ERROR : NO_ERROR;
}