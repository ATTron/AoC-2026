#include "common.h"

void open_file(const char *path, void (*callback)(const char *, Reader r)) {
  FILE *fp = fopen(path, "r");
  char *line = NULL;
  size_t size = 0;
  ssize_t nread;

  if (!fp) {
    perror(path);
    exit(-1);
  }

  while ((nread = getline(&line, &size, fp)) != EOF) {
    Reader r = {.fp = fp, .size = size, .nread = nread};
    if (callback != NULL) {
      callback(line, r);
    }
  }

  free(line);
  fclose(fp);
}

int usage_check(int argc, char **argv) {
  if (argc == 1) {
    printf("Usage: %s <input path>\n", argv[0]);
    return -1;
  }
  return 0;
}
