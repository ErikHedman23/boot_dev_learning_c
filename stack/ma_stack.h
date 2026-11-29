#pragma once
#include <stdio.h>

typedef struct {
  int x;
  int y;
} coord_t;

void printMessageOne(void);
void printMessageTwo(void);
void printMessageThree(void);
void printStackPointerDiff(void);

coord_t new_coord(int x, int y);
