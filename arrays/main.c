#include "arr.h"
#include "strct.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void test_for_loop(const char *src);

int main(void) {

  graphics_t graphics_array[10] = {
      {60, 1080, 1920},  {30, 720, 1280},  {144, 1440, 2560}, {75, 900, 1600},
      {120, 1080, 1920}, {60, 2160, 3840}, {240, 1080, 1920}, {60, 768, 1366},
      {165, 1440, 2560}, {90, 1200, 1920},
  };

  // dump_graphics(graphics_array);
  // dump_graphics_2(graphics_array);

  int arr[5] = {1, 2, 3, 4, 5};
  int *arr_p = arr;
  // core_utils_func(arr);
  // printf("sizeof arr_p: %zu\n", sizeof(arr_p));
  // printf("sizeof arr: %zu\n", sizeof(arr));

  char str1[50] = "Hello";
  const char *str2 = ", World!";

  concat_strings(str1, str2);

  printf("str1: %s\n", str1);

  // test_for_loop(str1);

  TextBuffer tb = {.buffer = "some text", .length = 9};

  int result = smart_append(&tb, " hello there");

  printf("%d\ntb.buffer = %s\n", result, tb.buffer);

  int result_2 = smart_append(&tb, " this is a much longer string that will "
                                   "definitely not fit in the buffer");
  printf("%d\ntb.buffer = %s\n", result_2, tb.buffer);

  http_error_code_t code = HTTP_BAD_REQUEST;

  printf("Http error code is: %s\n", http_to_str(code));

  printf("The sizeof http_error_code_t: %zu\n", sizeof(http_error_code_t));
  printf("The sizeof code: %zu\n", sizeof(code));

  return 0;
}

void update_file(int filedata[200], int new_filetype, int new_num_lines) {
  filedata[1] = new_num_lines;
  filedata[2] = new_filetype;
  filedata[199] = 0;
}

void dump_graphics(graphics_t gsettings[10]) {
  int *ptr = (int *)gsettings;
  for (int i = 0; i < 30; i++) {
    printf("settings[%d] = %d\n", i, ptr[i]);
  }
}

void dump_graphics_2(graphics_t gsettings[10]) {
  for (int i = 0; i < 10; i++) {
    printf("settings[%d].fps = %d; settings[%d].height = "
           "%d; settings[%d].width = %d\n",
           i, gsettings[i].fps, i, gsettings[i].height, i, gsettings[i].width);
  }
}

void core_utils_func(int core_utilization[]) {
  printf("sizeof core_utilization in core_utils_func: %zu\n",
         sizeof(&core_utilization));
}

void concat_strings(char *str1, const char *str2) {
  while (*str1 != '\0') {
    str1++;
  }

  while ((*str1++ = *str2++) != '\0') {
  }
  // while (true) {
  //   *str1 = *str2;
  //
  //   if (*str2 == '\0') {
  //     break;
  //   }
  //   *str1++;
  //   *str2++;
  // }
}

void test_for_loop(const char *src) {
  for (int i = 0; i < sizeof(src) - 1; i++) {
    printf("%c\n", src[i]);
  }
}

int smart_append(TextBuffer *dest, const char *src) {
  if (dest == NULL || src == NULL) {
    return 1;
  }

  // create an arbitrary max buffer size of 64 bytes:
  size_t max_buffer_size = 64;

  // grab the current length of the src string:
  size_t src_len = strlen(src);

  // grab the remaining space of the max buffer - destination length - 1 to
  // include the null terminator:
  int remaing_space = max_buffer_size - dest->length - 1;

  // if the src length is > than the remaining space, copy over as much as
  // possible, updte the destination length to be the current destiation length
  // + the remaning space (the amount we can append from the src string), and
  // return 1 to indicate a failure:
  if (src_len > remaing_space) {
    strncat(dest->buffer, src, remaing_space);
    dest->length = dest->length + remaing_space;
    return 1;
  }

  // otherwise: strcat the entire src string to the end of the dest->buffer,
  // update the dest->length to be the dest->length + the src length, and return
  // 0 to indicate a success:
  strcat(dest->buffer, src);
  dest->length = dest->length + src_len;
  return 0;
}
// commenting out for now due to type redifining in strct.h file
//
//  snekobject_t new_node(char *name) {
//    snekobject_t node = {
//        .name = name,
//        .child = NULL,
//    };
//    return node;
//  }

employee_t create_employee(int id, char *name) {
  employee_t emp = {
      .id = id,
      .name = name,
      .department = NULL,
  };
  return emp;
}

department_t create_department(char *name) {
  department_t dept = {
      .name = name,
      .manager = NULL,
  };
  return dept;
}

void assign_employee(employee_t *emp, department_t *department) {
  emp->department = department;
}

void assign_manager(department_t *dept, employee_t *manager) {
  dept->manager = manager;
}

char *http_to_str(http_error_code_t code) {
  switch (code) {
  case HTTP_BAD_REQUEST:
    return "400 Bad Request";
  case HTTP_UNAUTHORIZED:
    return "401 Unauthorized";
  case HTTP_NOT_FOUND:
    return "418 I AM A TEAPOT!";
  case HTTP_TEAPOT:
    return "418 I AM A TEAPOT!";
  case HTTP_INTERNAL_SERVER_ERROR:
    return "500 Internal Server Error";
  default:
    return "Unknown HTTP status code";
  }
}

void format_object(snek_object_t obj, char *buffer) {
  switch (obj.kind) {
  case INTEGER:
    sprintf(buffer, "int:%d", obj.data.v_int);
    break;
  case STRING:
    sprintf(buffer, "string:%s", obj.data.v_string);
  }
}

snek_object_t new_integer(int i) {
  return (snek_object_t){
      .kind = INTEGER,
      .data = {.v_int = i},
  };
}

snek_object_t new_string(char *str) {
  // NOTE: We will learn how to copy this data later.
  return (snek_object_t){
      .kind = STRING,
      .data = {.v_string = str},
  };
}
