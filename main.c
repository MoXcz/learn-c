#include "checklist.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  if (argc >= 2) {
    if (strcmp(argv[1], "-h") == 0) {
      printf("launch - just ask Egon how it works\n");
      return EXIT_SUCCESS;
    }
  }
  FILE *input = stdin;

  if (argc >= 2) {
    input = fopen(argv[1], "r");
    if (!input) {
      perror("Opening input");
      return EXIT_FAILURE;
    }
  }

  int count = 0;
  char steps[256];

  while (fgets(steps, sizeof(steps), input)) {
    size_t len = strlen(steps);
    if (len > 0 && steps[len - 1] == '\n') {
      steps[len - 1] = '\0';
    }
    count++;
    print_step(count, steps);
  }

  int read_failed = ferror(input);
  if (input != stdin) {
    fclose(input);
  }
  if (read_failed) {
    perror("Reading input");
    return EXIT_FAILURE;
  }

  if (count == 0) {
    fprintf(stderr, "No launch steps\n");
    return EXIT_FAILURE;
  }

  if (argc > 2) {
    FILE *output = fopen(argv[2], "w");
    if (!output) {
      perror("Opening report");
      return EXIT_FAILURE;
    }

    int write_result = fprintf(output, "%d steps ready for launch\n", count);
    int close_result = fclose(output);
    if (write_result < 0 || close_result == EOF) {
      perror("Saving report");
      return EXIT_FAILURE;
    }
  }
  return EXIT_SUCCESS;
}
