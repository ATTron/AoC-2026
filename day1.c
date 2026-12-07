#include "common.h"

#include <stdio.h>
#include <unistd.h>

item invoice_ids[LIMIT];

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
  if (argc == 1) {
    printf("Usage: %s <input path>\n", argv[0]);
    return -1;
  }

  initialize_array(invoice_ids);

  const char *path = argv[1];

  open_file(path, process_line);

  sort_items(invoice_ids);
  print_answer();
  return 0;
}
