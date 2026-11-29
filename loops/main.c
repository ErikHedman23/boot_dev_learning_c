#include "erk_nums.h"
#include "loops.h"
#include <stdio.h>

i32 main(void) {

  print_numbers(0, 10);
  print_numbers_reverse(0, 10);

  print_numbers_reverse_do_while(0, 10);
  return 0;
}

// for loop:
void print_numbers(int start, int end) {
  printf("for loop:\n");
  for (i8 i = start; i <= end; i++) {
    printf("%d\n", i);
  }
}

// a function that prints numbers in reverse using while loop
void print_numbers_reverse(int start, int end) {
  printf("while loop:\n");
  while (end >= start) {
    printf("%d\n", end);
    end--;
  }
}

void print_numbers_reverse_do_while(int start, int end) {
  printf("do_while loop:\n");
  do {
    printf("%d\n", end);
    end--;
  } while (end >= start);
}
