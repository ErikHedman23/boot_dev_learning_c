#pragma once
#include <string.h>

void update_file(int filedata[200], int new_filetype, int new_num_lines);

typedef struct Graphics {
  int fps;
  int height;
  int width;
} graphics_t;

typedef struct {
  size_t length;
  char buffer[64];
} TextBuffer;

void dump_graphics(graphics_t gsettings[10]);
void core_utils_func(int core_utilization[]);
void dump_graphics_2(graphics_t gsettings[10]);
void concat_strings(char *str1, const char *str2);
int smart_append(TextBuffer *dest, const char *src);

typedef struct SnekObject snekobject_t;

// typedef struct SnekObject {
//   char *name;
//   snekobject_t *child;
// } snekobject_t;

snekobject_t new_node(char *name);
