#ifndef IPC_ADMIN_H
#define IPC_ADMIN_H


int setup_admin_fifo(const char *fifo_path);

void check_admin_fifo(int fifo_fd);

void cleanup_admin_fifo(const char *fifo_path, int fifo_fd);

#endif

