#include "common.h"

#include <stdio.h>
#include <unistd.h>

#define LIMIT 1000

typedef struct {
  int key;
  int value;
} item;

item invoice_ids[LIMIT];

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

void initialize_array(item invoice_ids[static LIMIT]) {
  for (int i = 0; i < LIMIT; i++) {
    item current = {i, 0};
    invoice_ids[i] = current;
  }
}

void process_line(const char *line, Reader _) {
  increment_value(invoice_ids, line);
}

int get_answer_1(void) {
  return invoice_ids[LIMIT - 1].key * invoice_ids[LIMIT - 2].key *
         invoice_ids[LIMIT - 3].key;
}

int get_answer_2(void) {
  int answer = 1;
  int count = 0;
  for (int i = 0; i < LIMIT; i++) {
    if (invoice_ids[i].value == 0) {
      continue;
    }
    if (count < 3) {
      answer *= invoice_ids[i].key;
      count++;
    } else {
      break;
    }
  }
  return answer;
}

void print_answer(void) {
  int answer = get_answer_1();
  int answer_2 = get_answer_2();
  printf("##############################\n");
  printf("\tAOC Day 1 Part 1 Answer: %d\n", answer);
  printf("\tAOC Day 1 Part 2 Answer: %d\n", answer_2);
  printf("##############################\n");
}

int main(int argc, char **argv) {
  if (usage_check(argc, argv) == -1)
    return -1;

  initialize_array(invoice_ids);

  const char *path = argv[1];

  open_file(path, process_line);

  sort_items(invoice_ids);
  print_answer();
  return 0;
}
