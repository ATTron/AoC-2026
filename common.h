#pragma once

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIMIT 1000

typedef struct {
  int key;
  int value;
} item;

typedef struct {
  FILE *fp;
  size_t size;
  ssize_t nread;
} Reader;

void initialize_array(item invoice_ids[LIMIT]);
item *binary_search(item *items, size_t size, const char *key);
void increment_value(item *items, const char *key);
void sort_items(item *items);
void open_file(const char *path, void (*callback)(const char *, Reader r));
int usage_check(int argc, char **argv);
