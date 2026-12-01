#include "snek_object.h"
#include <_string.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
  snek_object_t *snek_int = new_snek_integer(8);
  snek_object_t *snek_float = new_snek_float(3.14);

  printf("snek_int value: <%d>; kind: <%s>\n", snek_int->data.v_int,
         get_kind_name(snek_int->kind));
  printf("snek_float value: <%f>; kind: <%s>\n", snek_float->data.v_float,
         get_kind_name(snek_float->kind));

  snek_object_t *snek_string = new_snek_string("this is the value!!!!");
  printf("snek_string_value: %s\n", snek_string->data.v_string);

  snek_object_t *snek_vector3 =
      new_snek_vector3(snek_int, snek_float, snek_string);
  printf("x: <%d>\n", snek_vector3->data.v_vector3.x->data.v_int);
  printf("y: <%f>\n", snek_vector3->data.v_vector3.y->data.v_float);
  printf("z: <%s>\n", snek_vector3->data.v_vector3.z->data.v_string);

  snek_object_t *snek_array = new_snek_array(5);

  printf("size of array: <%zu>\n", snek_array->data.v_array.size);
  snek_array->data.v_array.elements[0] = snek_int;
  snek_array->data.v_array.elements[1] = snek_float;
  snek_array->data.v_array.elements[2] = snek_string;

  for (int i = 0; i < 3; i++) {
    switch (snek_array->data.v_array.elements[i]->kind) {
    case INTEGER:
      printf("Value: <%d>\n", snek_array->data.v_array.elements[i]->data.v_int);
      break;
    case FLOAT:
      printf("Value: <%f>\n",
             snek_array->data.v_array.elements[i]->data.v_float);
      break;
    case STRING:
      printf("Value: <%s>\n",
             snek_array->data.v_array.elements[i]->data.v_string);
      break;
    default:
      printf("Unsupported type currently cause I am tired lol.\n");
      break;
    }
  }

  snek_object_t *snek_array2 = new_snek_array(2);
  snek_object_t *test_snek_int = new_snek_integer(55);
  bool set_correctly = snek_array_set(snek_array2, 0, test_snek_int);

  printf("set_correctly: <%d>\n", set_correctly);
  printf("value at index 0: <%d>\n",
         snek_array2->data.v_array.elements[0]->data.v_int);

  snek_object_t *element_string = snek_array_get(snek_array, 2);

  printf("snek_array string value: <%s>\n", element_string->data.v_string);
  printf("snek_array length: <%d>\n", snek_length(snek_array));

  snek_object_t *snek_string2 = new_snek_string("hello, world!");
  snek_object_t *snek_string3 = new_snek_string(" my name is, jeff...");
  snek_object_t *combined_string = snek_add(snek_string2, snek_string3);

  printf("combined_string: <%s>\n", combined_string->data.v_string);

  free(snek_int);
  free(snek_float);
  free(snek_string);
  free(snek_vector3);
  free(snek_array);
  free(test_snek_int);
  free(snek_array2);
  free(snek_string2);
  free(snek_string3);

  return 0;
}

snek_object_t *new_snek_integer(int value) {
  snek_object_t *snek_object = malloc(sizeof(snek_object_t));

  if (snek_object == NULL) {
    return NULL;
  }

  snek_object->kind = INTEGER;
  snek_object->data.v_int = value;
  return snek_object;
}

snek_object_t *new_snek_float(float value) {
  snek_object_t *snek_object = malloc(sizeof(snek_object_t));

  if (snek_object == NULL) {
    return NULL;
  }

  snek_object->kind = FLOAT;
  snek_object->data.v_float = value;
  return snek_object;
}

snek_object_t *new_snek_string(char *value) {
  snek_object_t *snek_object = malloc(sizeof(snek_object_t));
  if (snek_object == NULL) {
    return NULL;
  }
  size_t len = strlen(value);
  char *alloc_str = malloc(sizeof(char *) * len + 1);
  if (alloc_str == NULL) {
    free(snek_object);
    return NULL;
  }

  strcpy(alloc_str, value);
  snek_object->kind = STRING;
  snek_object->data.v_string = alloc_str;
  return snek_object;
}

snek_object_t *new_snek_vector3(snek_object_t *x, snek_object_t *y,
                                snek_object_t *z) {
  // First, check if any of the snek_objects are null, and if so, return NULL:
  if (x == NULL || y == NULL || z == NULL) {
    return NULL;
  }

  // Allocate memory for a new snek_object_t:
  snek_object_t *snek_object = malloc(sizeof(snek_object_t));
  if (snek_object == NULL) {
    return NULL;
  }
  // Assign the type (kind), and pass in the data to the v_vector3 type:
  snek_object->kind = VECTOR3;
  snek_object->data.v_vector3 = (snek_vector_t){.x = x, .y = y, .z = z};

  refcount_inc(snek_object->data.v_vector3.x);
  refcount_inc(snek_object->data.v_vector3.y);
  refcount_inc(snek_object->data.v_vector3.z);

  return snek_object;
}

snek_object_t *new_snek_array(size_t size) {
  snek_object_t *snek_object = malloc(sizeof(snek_object_t));
  if (snek_object == NULL) {
    return NULL;
  }

  snek_object_t **snek_object_array = calloc(size, sizeof(snek_object_t));
  if (snek_object_array == NULL) {
    free(snek_object);
    return NULL;
  }

  snek_object->kind = ARRAY;
  snek_array_t snek_array = {
      .size = size,
      .elements = snek_object_array,
  };
  snek_object->data.v_array = snek_array;
  return snek_object;
}

bool snek_array_set(snek_object_t *snek_obj, size_t index,
                    snek_object_t *value) {
  if (snek_obj == NULL || value == NULL) {
    return false;
  }

  if (snek_obj->kind != ARRAY) {
    return false;
  }
  if (index > snek_obj->data.v_array.size || index < 0) {
    return false;
  }

  if (snek_obj->data.v_array.elements[index] != NULL) {
    refcount_dec(snek_obj->data.v_array.elements[index]);
  }
  snek_obj->data.v_array.elements[index] = value;
  refcount_inc(value);
  return true;
}

snek_object_t *snek_array_get(snek_object_t *snek_obj, size_t index) {
  if (snek_obj == NULL) {
    return NULL;
  }

  if (snek_obj->kind != ARRAY) {
    return NULL;
  }

  if (index > snek_obj->data.v_array.size || index < 0) {
    return NULL;
  }

  snek_object_t *element = snek_obj->data.v_array.elements[index];
  return element;
}

int snek_length(snek_object_t *obj) {
  if (obj == NULL) {
    return -1;
  }

  switch (obj->kind) {
  case INTEGER:
    return 1;
  case FLOAT:
    return 1;
  case STRING:
    return strlen(obj->data.v_string);
  case VECTOR3:
    return 3;
  case ARRAY:
    return obj->data.v_array.size;
  default:
    return -1;
  }
}

snek_object_t *snek_add(snek_object_t *a, snek_object_t *b) {
  if (a == NULL || b == NULL) {
    return NULL;
  }

  switch (a->kind) {
  case INTEGER:
    switch (b->kind) {
    case INTEGER:
      return new_snek_integer(a->data.v_int + b->data.v_int);
    case FLOAT:
      return new_snek_float((float)a->data.v_int + b->data.v_float);
    default:
      return NULL;
    }
  case FLOAT:
    switch (b->kind) {
    case INTEGER:
      return new_snek_float(a->data.v_float + (float)b->data.v_int);
    case FLOAT:
      return new_snek_float(a->data.v_float + b->data.v_float);
    default:
      return NULL;
    }
  case STRING:
    if (b->kind != STRING) {
      return NULL;
    }
    size_t new_len = strlen(a->data.v_string) + strlen(b->data.v_string) + 2;
    char *temp_string = calloc(new_len, sizeof(char *));
    strcat(temp_string, a->data.v_string);
    strcat(temp_string, b->data.v_string);
    snek_object_t *snek_string = new_snek_string(temp_string);
    free(temp_string);
    return snek_string;
  case VECTOR3:
    if (b->kind != VECTOR3) {
      return NULL;
    }
    snek_object_t *snek_vec3 =
        new_snek_vector3(snek_add(a->data.v_vector3.x, b->data.v_vector3.x),
                         snek_add(a->data.v_vector3.y, b->data.v_vector3.y),
                         snek_add(a->data.v_vector3.z, b->data.v_vector3.z));
    return snek_vec3;
  case ARRAY:
    switch (b->kind) {
    case ARRAY:
      size_t a_len = (size_t)snek_length(a);
      size_t b_len = (size_t)snek_length(b);
      size_t length = a_len + b_len;

      snek_object_t *array = new_snek_array(length);

      for (size_t i = 0; i < a_len; i++) {
        snek_array_set(array, i, snek_array_get(a, i));
      }

      for (size_t i = 0; i < b_len; i++) {
        snek_array_set(array, i + a_len, snek_array_get(b, i));
      }
      return array;
    default:
      return NULL;
    }
  default:
    return NULL;
  }
}

snek_object_t *_new_snek_object(void) {
  snek_object_t *snek_object = calloc(1, sizeof(snek_object_t));
  if (snek_object == NULL) {
    return NULL;
  }

  snek_object->refcount = 1;
  return snek_object;
}

void refcount_inc(snek_object_t *obj) {
  if (obj == NULL) {
    return;
  }

  obj->refcount++;
}

void refcount_dec(snek_object_t *obj) {
  if (obj == NULL) {
    return;
  }
  if (obj->refcount == 0) {
    refcount_free(obj);
    return;
  }

  // Decrement the refcount:
  --obj->refcount;

  if (obj->refcount == 0) {
    refcount_free(obj);
    return;
  }
  return;
}

void refcount_free(snek_object_t *obj) {
  switch (obj->kind) {
  case INTEGER:
  case FLOAT:
    break;
  case STRING:
    free(obj->data.v_string);
    break;
  case VECTOR3:
    refcount_dec(obj->data.v_vector3.x);
    refcount_dec(obj->data.v_vector3.y);
    refcount_dec(obj->data.v_vector3.z);
    break;
  case ARRAY:
    for (int i = 0; i < obj->data.v_array.size - 1; i++) {
      refcount_dec(obj->data.v_array.elements[i]);
    }
    free(obj->data.v_array.elements);
    break;
  default:
    assert(false);
    break;
  }

  free(obj);
}

const char *get_kind_name(snek_object_kind_t current_kind) {
  static const char *kind_names[] = {"INTEGER", "FLOAT", "STRING", "VECTOR3",
                                     "ARRAY"};

  if (current_kind >= 0 && current_kind < KIND_COUNT) {
    return kind_names[current_kind];
  }

  return "UNKNOWN_KIND";
}
