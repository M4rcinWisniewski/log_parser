#include "../include/parser.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

int parse_log_line(const char *raw_line, size_t line_num, LogEntry *out) {
  if (raw_line == NULL || out == NULL) {
    return -1;
  }

  // %31[^]] reads up to 31 chars until it hits ']'
  // %511[^\n] reads up to 511 chars until the newline
  int matched = sscanf(raw_line, "[%31[^]]] [%31[^]]] %511[^\n]",
                       out->timestamp, out->tag, out->message);

  if (matched != 3) {
    return -1;
  }

  out->line_number = line_num;
  return 0;
}
