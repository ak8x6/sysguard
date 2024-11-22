#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include "../include/ipc_admin.h"
#include "../include/process_manager.h"

int setup_admin_fifo(const char *fifo_path) {
    unlink(fifo_path);
    if (mkfifo(fifo_path, 0666) == -1) {
        perror("mkfifo");
        exit(1);
    }

    int fifo_fd = open(fifo_path, O_RDWR | O_NONBLOCK);
    if (fifo_fd == -1) {
        perror("open fifo");
        exit(1);
    }
    return fifo_fd;
}

void check_admin_fifo(int fifo_fd) {
    char fifo_buf[32];
    ssize_t rn = read(fifo_fd, fifo_buf, sizeof(fifo_buf) - 1);
    if (rn > 0) {
        fifo_buf[rn] = '\0';
        if (strncmp(fifo_buf, "STATUS", 6) == 0) {
            printf("\n--- SysGuard Status ---\n");
            for (int i = 0; i < num_pids; i++) {
                printf("PID: %d | CMD: %s\n", pids[i], cmds[i]);
            }
            printf("-----------------------\n");
        }
    }
}

void cleanup_admin_fifo(const char *fifo_path, int fifo_fd) {
    close(fifo_fd);
    unlink(fifo_path);
}

