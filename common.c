#include "common.h"
#include <stdio.h>
#include <stdlib.h>

void sort_items(item *items) {
  for (int i = 0; i < LIMIT; i++) {
    int min_idx = i;
    for (int j = i + 1; j < LIMIT; j++) {
      if (items[j].value < items[min_idx].value) {
        min_idx = j;
      }
    }

    item temp = items[min_idx];
    items[min_idx] = items[i];
    items[i] = temp;
  }
}

void initialize_array(item invoice_ids[static LIMIT]) {
  for (int i = 0; i < LIMIT; i++) {
    item current = {i, 0};
    invoice_ids[i] = current;
  }
}

item *binary_search(item *items, size_t size, const char *key) {
  size_t low = 0;
  size_t high = size;
  long target = atol(key);

  while (low < high) {
    size_t mid = (low + high) / 2;

    if (items[mid].key == target) {
      return &items[mid];
    }

    if (items[mid].key > target) {
      high = mid;
    } else {
      low = mid + 1;
    }
  }
  return NULL;
}

void increment_value(item *items, const char *key) {
  item *line_item = binary_search(items, LIMIT, key);
  if (!line_item) {
    fprintf(stderr, "bad id: %s", key);
    exit(-1);
  }

  line_item->value++;
}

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
