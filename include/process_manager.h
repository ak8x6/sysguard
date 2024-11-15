#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H

#include <sys/types.h>
#include <signal.h>

#define MAX_PIDS 128

extern pid_t pids[MAX_PIDS];
extern char cmds[MAX_PIDS][256];
extern int num_pids;
extern volatile sig_atomic_t shutting_down;


void setup_signals(void);

void launch_services(void);

void shutdown_services(void);

#endif

