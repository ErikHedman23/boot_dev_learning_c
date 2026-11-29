#include "coord.h"
#include <stdio.h>

int main(void) {

  Coordinate coord = new_coord(23, 32, 94);
  printf("Coordinates:\nx: %d\ny: %d\nz: %d\n", coord.x, coord.y, coord.z);

  Coordinate coord_2 = {
      .x = 2,
      .y = 3,
      .z = 4,
  };

  Coordinate coord_3 = scale_coordinate(coord_2, 2);

  printf("Coordinates_3:\nx: %d\ny: %d\nz: %d\n", coord_3.x, coord_3.y,
         coord_3.z);

  return 0;
}

Coordinate new_coord(int x, int y, int z) {
  // Coordinate coord = {
  //     .x = x,
  //     .y = y,
  //     .z = z,
  // };
  return (Coordinate){.x = x, .y = y, .z = z};
}

Coordinate scale_coordinate(Coordinate coord, int factor) {
  return (Coordinate){
      .x = coord.x * factor,
      .y = coord.y * factor,
      .z = coord.z * factor,
  };
}
