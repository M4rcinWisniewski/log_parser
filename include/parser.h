#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>

typedef struct {
  size_t line_number;
  char timestamp[32];
  char tag[32];
  char message[512];
} LogEntry;

int parse_log_line(const char *raw_line, size_t line_num, LogEntry *out);

#endif
