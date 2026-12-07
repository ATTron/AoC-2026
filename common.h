#pragma once

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  FILE *fp;
  size_t size;
  ssize_t nread;
} Reader;

void open_file(const char *path, void (*callback)(const char *, Reader r));
int usage_check(int argc, char **argv);
