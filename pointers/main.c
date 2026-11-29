#include "po.h"
#include <stdio.h>

int main(void) {
  printf("sizeof: <%zu>\n", size_of_addr(1000));

  codefile_t t = {.lines = 3, .filetype = 1};
  // codefile_t *p_t = &t;

  codefile_t new_t = change_filetype(&t, 2);

  printf("new file type is: %d\n", new_t.filetype);

  return 0;
}

unsigned long size_of_addr(long long i) {
  unsigned long sizeof_snek_version = sizeof(&i);

  return sizeof_snek_version;
}

void coordinate_update_x(coordinate_t coord, int new_x) { coord.x = new_x; }

coordinate_t coordinate_update_and_return_x(coordinate_t coord, int new_x) {
  return (coordinate_t){.x = new_x, .y = coord.y, .z = coord.z};
}

codefile_t change_filetype(codefile_t *f, int new_filetype) {
  codefile_t new_f = *f;
  new_f.filetype = new_filetype;
  return new_f;
}
