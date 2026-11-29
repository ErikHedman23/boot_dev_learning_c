#pragma once

unsigned long size_of_addr(long long i);

typedef struct coordinate {
  int x;
  int y;
  int z;
} coordinate_t;

typedef struct CodeFile {
  int lines;
  int filetype;
} codefile_t;

void coordinate_update_x(coordinate_t coord, int new_x);
coordinate_t coordinate_update_and_return_x(coordinate_t coord, int new_x);
codefile_t change_filetype(codefile_t *f, int new_filetype);
