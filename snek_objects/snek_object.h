#pragma once
#include <stdbool.h>
#include <stdlib.h>

typedef struct SnekObject snek_object_t;

typedef enum {
  INTEGER,
  FLOAT,
  STRING,
  VECTOR3,
  ARRAY,
  KIND_COUNT
} snek_object_kind_t;

typedef struct SnekArray {
  size_t size;
  snek_object_t **elements;
} snek_array_t;

typedef struct {
  snek_object_t *x;
  snek_object_t *y;
  snek_object_t *z;
} snek_vector_t;

typedef union SnekObjectData {
  int v_int;
  float v_float;
  char *v_string;
  snek_vector_t v_vector3;
  snek_array_t v_array;
} snek_object_data_t;

struct SnekObject {
  snek_object_kind_t kind;
  snek_object_data_t data;
  int refcount;
};

snek_object_t *new_snek_integer(int value);
snek_object_t *new_snek_float(float value);
snek_object_t *new_snek_string(char *value);
snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y,
                                snek_object_t *z);
snek_object_t *new_snek_array(size_t size);
bool snek_array_set(snek_object_t *snek_obj, size_t index,
                    snek_object_t *value);
snek_object_t *snek_array_get(snek_object_t *snek_obj, size_t index);
int snek_length(snek_object_t *obj);
snek_object_t *snek_add(snek_object_t *a, snek_object_t *b);
snek_object_t *_new_snek_object(void);
void refcount_inc(snek_object_t *obj);
void refcount_dec(snek_object_t *obj);
void refcount_free(snek_object_t *obj);
const char *get_kind_name(snek_object_kind_t current_kind);
