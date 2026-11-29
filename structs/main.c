#include "coord.h"
#include <stdio.h>

int main(void) {
  Coordinate c = new_coord(1, 2, 3);
  printf("x %d, y %d, z %d\n", c.x, c.y, c.z);
}

Coordinate new_coord(int x, int y, int z) {
  return (Coordinate){.x = x, .y = y, .z = z};
}
