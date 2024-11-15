#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include "../include/process_manager.h"

pid_t pids[MAX_PIDS];
char cmds[MAX_PIDS][256];
int num_pids = 0;
volatile sig_atomic_t shutting_down = 0;

void handle_sigint(int sig) {
    (void)sig;
    shutting_down = 1;
}

void handle_sigchld(int sig) {
    (void)sig;
    int status;
    pid_t pid;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (shutting_down) continue;

        for (int i = 0; i < num_pids; i++) {
            if (pids[i] == pid) {
                printf("Process %d (%s) died. Restarting...\n", pid, cmds[i]);

                pid_t new_pid = fork();
                if (new_pid < 0) {
                    perror("fork");
                    break;
                }

                if (new_pid == 0) {
                    char cmd_copy[256];
                    strncpy(cmd_copy, cmds[i], 255);
                    cmd_copy[255] = '\0';

                    char *args[32];
                    int arg_idx = 0;
                    char *token = strtok(cmd_copy, " ");
                    while (token != NULL && arg_idx < 31) {
                        args[arg_idx++] = token;
                        token = strtok(NULL, " ");
                    }
                    args[arg_idx] = NULL;

                    execvp(args[0], args);
                    perror("execvp");
                    exit(1);
                } else {
                    pids[i] = new_pid;
                }
                break;
            }
        }
    }
}

void setup_signals(void) {
    struct sigaction sa;
    sa.sa_handler = handle_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    struct sigaction sa_int;
    sa_int.sa_handler = handle_sigint;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;
    if (sigaction(SIGINT, &sa_int, NULL) == -1) {
        perror("sigaction SIGINT");
        exit(1);
    }
}

void launch_services(void) {
    for (int i = 0; i < num_pids; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            exit(1);
        }

        if (pid == 0) {
            char cmd_copy[256];
            strncpy(cmd_copy, cmds[i], 255);
            cmd_copy[255] = '\0';

            char *args[32];
            int arg_idx = 0;
            char *token = strtok(cmd_copy, " ");
            while (token != NULL && arg_idx < 31) {
                args[arg_idx++] = token;
                token = strtok(NULL, " ");
            }
            args[arg_idx] = NULL;

            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else {
            pids[i] = pid;
        }
    }
}

void shutdown_services(void) {
    printf("\nShutting down services...\n");
    signal(SIGCHLD, SIG_DFL);
    for (int i = 0; i < num_pids; i++) {
        kill(pids[i], SIGTERM);
        waitpid(pids[i], NULL, 0);
    }
}
