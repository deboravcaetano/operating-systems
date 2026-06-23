#include "controller/execute.h"

int main(int argc, char *argv[]) {

    // evita processos zombies: kernel recolhe automaticamente os filhos
    signal(SIGCHLD, SIG_IGN);

    CtrInfo ci;

    int r = load_controller_info(&ci, argc, argv);

    if (r == NO_ERROR)
        r = execute_controller(&ci);

    return (unload_controller_info(&ci, true) == ERROR || r == ERROR)
               ? ERROR
               : NO_ERROR;
}