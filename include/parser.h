#ifndef PARSER_H
#define PARSER_H

#define BUF_SIZE 1024


int parse_config(const char *filename, char cmds[][256], int max_cmds);

#endif

