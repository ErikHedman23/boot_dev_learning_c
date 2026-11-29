#include "ma_stack.h"

int main() {
  // printMessageOne();
  // printMessageTwo();
  // printMessageThree();
  const int pool_size = 1024 * 10;
  char snek_pool[pool_size];
  snek_pool[0] = 's';
  snek_pool[1] = 'n';
  snek_pool[2] = 'e';
  snek_pool[3] = 'k';
  snek_pool[4] = '\0';

  printf("Size of pool: %d\n", pool_size);
  printf("Initial string: %s\n", snek_pool);

  coord_t c1 = new_coord(10, 20);
  coord_t c2 = new_coord(30, 40);
  coord_t c3 = new_coord(50, 60);

  printf("c1: %d, %d\n", c1.x, c1.y);
  printf("c2: %d, %d\n", c2.x, c2.y);
  printf("c3: %d, %d\n", c3.x, c3.y);
  return 0;
}

// __attribute__((noinline)) helps the compiler behave; don't worry about it
__attribute__((noinline)) void printMessageOne(void) {
  printStackPointerDiff();
  const char *message = "Dark mode?\n";
  printf("%s\n", message);
}

__attribute__((noinline)) void printMessageTwo(void) {
  printStackPointerDiff();
  const char *message = "More like...\n";
  printf("%s\n", message);
}

__attribute__((noinline)) void printMessageThree(void) {
  printStackPointerDiff();
  const char *message = "dark roast.\n";
  printf("%s\n", message);
}

// don't touch below this line

void printStackPointerDiff(void) {
  static void *last_sp = NULL;
  void *current_sp;
  current_sp = __builtin_frame_address(0);
  long diff;
  if (last_sp == NULL) {
    last_sp = current_sp;
    diff = 0;
  } else {
    diff = (char *)last_sp - (char *)current_sp;
  }
  printf("---------------------------------\n");
  printf("Stack pointer offset: %ld bytes\n", diff);
  printf("---------------------------------\n");
}

coord_t new_coord(int x, int y) {
  return (coord_t){
      .x = x,
      .y = y,
  };
}
