#include "./include/parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Not enough arguments.\n");
    return EXIT_FAILURE;
  }
  // Open the file
  FILE *log_file_ptr;
  log_file_ptr = fopen(argv[1], "r");

  // check if file exist (i.e. not NULL)
  if (log_file_ptr == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  // fixed-size stack buffer
  char line[1024];
  size_t total_lines = 0;
  size_t matched_lines = 0;
  // checks if second argument to match was passed
  const char *filter = (argc >= 3) ? argv[2] : NULL;

  while (fgets(line, sizeof(line), log_file_ptr) != NULL) {
    total_lines++;
    if (filter == NULL || strstr(line, filter) != NULL) {
      LogEntry entry;
      if (parse_log_line(line, total_lines, &entry) == 0) {
        printf("[Line %zu] %s | %s -> %s\n", entry.line_number, entry.timestamp,
               entry.tag, entry.message);
      } else {
        printf("[Line %zu] (unparsed) %s", total_lines, line);
      }
      matched_lines++;
    }
  }

  printf("[total lines: %zu] matched lines: %zu\n", total_lines, matched_lines);
  fclose(log_file_ptr);
  return 0;
}
