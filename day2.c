#include "common.h"
#include <stdio.h>

typedef enum { r = 0, o = 1, y = 2, g = 3, b = 4, v = 5, e = -1 } color;

color current_position = r;
color current_position_2 = r;
int distance_travelled_p1 = 0;
int distance_travelled_p2 = 0;

color pick_next_color(color c) { return (c + 5) % 6; }

int distance(color from, color to) {
  if (from == to) {
    return 6;
  }
  int d = (to - from + 6) % 6;
  return d;
}

color char_to_color(char c) {
  switch (c) {
  case 'r':
    return r;
  case 'o':
    return o;
  case 'y':
    return y;
  case 'g':
    return g;
  case 'b':
    return b;
  case 'v':
    return v;
  default:
    return e;
  }
}

void run_totals(const char *route, ssize_t size, color c) {
  int first = 0;
  for (ssize_t i = 0; i < size; i++) {
    color r2c = char_to_color(route[i]);
    if (r2c == c) {
      if (first == 0) {
        distance_travelled_p2 += distance(current_position_2, r2c);
        current_position_2 = r2c;
        first = 1;
      } else {
        distance_travelled_p2 += 6;
      }
    }
  }
}

void follow_route(char route) {
  color r2c = char_to_color(route);
  if (r2c == e) {
    return;
  }

  distance_travelled_p1 += distance(current_position, r2c);
  current_position = r2c;
}

void process_line(const char *line, Reader rd) {
  for (ssize_t i = 0; i < rd.nread; i++) {
    follow_route(line[i]);
  }
  color c = r;
  for (int i = 0; i < 6; i++) {
    run_totals(line, rd.nread, c);
    c = pick_next_color(c);
  }
}

int main(int argc, char **argv) {
  if (argc == 1) {
    printf("Usage %s <input path>\n", argv[0]);
    return -1;
  }

  const char *path = argv[1];
  open_file(path, process_line);

  printf("\n##############################\n");
  printf("\tAOC Day 2 Part 1 Answer: %d\n", distance_travelled_p1);
  printf("\tAOC Day 2 Part 2 Answer: %d\n", distance_travelled_p2);
  printf("##############################\n");
  return 0;
}
