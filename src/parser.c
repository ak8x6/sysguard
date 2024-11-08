#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include "../include/parser.h"

int parse_config(const char *filename, char cmds[][256], int max_cmds) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("open conf");
        exit(1);
    }

    char buf[BUF_SIZE];
    ssize_t nread = read(fd, buf, BUF_SIZE - 1);
    if (nread < 0) {
        perror("read");
        exit(1);
    }
    buf[nread] = '\0';
    close(fd);

    int count = 0;
    char *line = strtok(buf, "\n");
    while (line != NULL && count < max_cmds) {
        if (strlen(line) > 0) {
            strncpy(cmds[count], line, 255);
            cmds[count][255] = '\0';
            count++;
        }
        line = strtok(NULL, "\n");
    }
    return count;
}

