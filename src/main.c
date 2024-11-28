#include <stdio.h>
#include <unistd.h>
#include "../include/parser.h"
#include "../include/process_manager.h"
#include "../include/ipc_admin.h"

int main() {
    setup_signals();

    num_pids = parse_config("services.conf", cmds, MAX_PIDS);
    launch_services();

    const char *fifo_path = "sysguard.fifo";
    int fifo_fd = setup_admin_fifo(fifo_path);

    while (!shutting_down) {
        check_admin_fifo(fifo_fd);
        sleep(1);
    }

    shutdown_services();
    cleanup_admin_fifo(fifo_path, fifo_fd);

    return 0;
}

