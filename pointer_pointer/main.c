#include "pp.h"

int main(void) {

  // Create an int*
  int *int_p = NULL;

  // Pass in a reference to *int_p, which creates a **int_p. Since, it is a
  // reference to a pointer, thus a pointer to a pointer. It is different from
  // doing int *my_pointer = &not_a_pointer; <- this creates a pointer to a
  // value. Whereas: int **pointer_pointer = &already_a_pointer; <- creates a
  // pointer to a pointer.
  allocate_int(&int_p, 99);

  printf("Value of int_p: <%d>\n", *int_p);
  printf("Value of *int_p: <%p>\n", (void *)int_p);

  free(int_p);

  int count1 = 1;
  int count2 = 3;

  token_t token1 = {"Hello", 1, 1};

  token_t **token1_array = create_token_pointer_array(&token1, 1);

  for (size_t i = 0; i < count1; i++) {
    printf("token1_array[%zu]->literal: <%s>\n", i, token1_array[i]->literal);
    printf("token1_array[%zu]->line: <%d>\n", i, token1_array[i]->line);
    printf("token1_array[%zu]->column: <%d>\n", i, token1_array[i]->column);
  }

  for (size_t i = 0; i < count1; i++) {
    free(token1_array[i]);
  }

  free(token1_array);

  token_t token2[3] = {{"Foo", 1, 1},
                       {
                           "Bar",
                           2,
                           5,
                       },
                       {"Baz", 3, 10}};

  token_t **token2_array = create_token_pointer_array(token2, 3);

  for (size_t i = 0; i < count2; i++) {
    printf("token2_array[%zu]->literal: <%s>\n", i, token2_array[i]->literal);
    printf("token2_array[%zu]->line: <%d>\n", i, token2_array[i]->line);
    printf("token2_array[%zu]->column: <%d>\n", i, token2_array[i]->column);
  }

  for (size_t i = 0; i < count2; i++) {
    free(token2_array[i]);
  }

  free(token2_array);

  snek_float_t sf = {.value = 32, .name = "yooooo"};
  snek_zero_out(&sf, FLOAT);
  snek_int_t si = {.value = 32, .name = "yeeeeeeeeee"};
  snek_zero_out(&si, INTEGER);
  snek_bool_t sb = {.value = 1, .name = "yAAAAAAAAA"};
  snek_zero_out(&sb, BOOL);

  printf("\n\n");
  printf("sf.value = <%f>; sf.name = <%s>\n", sf.value, sf.name);
  printf("\n\n");
  printf("si.value = <%d>; si.name = <%s>\n", si.value, si.name);
  printf("\n\n");
  printf("sb.value = <%d>; sb.name = <%s>\n", sb.value, sb.name);

  int a = 1;
  int b = 2;

  printf("a before: %d\n", a);
  printf("b before: %d\n", b);

  swap_ints(&a, &b);

  printf("a after: %d\n", a);
  printf("b after: %d\n", b);

  char *a_str = "test";
  char *b_str = "123";

  printf("a_str before: %s\n", a_str);
  printf("b_strstr before: %s\n", b_str);

  swap_strings(&a_str, &b_str);

  printf("a_str after: %s\n", a_str);
  printf("b_str after: %s\n", b_str);

  char *x = "a long string";
  char *y = "another long string";

  printf("x before: %s\n", x);
  printf("y before: %s\n", y);

  swap(&x, &y, sizeof(char *));

  printf("x after: %s\n", x);
  printf("y after %s\n", y);

  return 0;
}

void allocate_int(int **pointer_pointer, int value) {
  int *p = (int *)malloc(sizeof(int));
  *pointer_pointer = p;
  **pointer_pointer = value;
}

token_t **create_token_pointer_array(token_t *tokens, size_t count) {
  token_t **token_pointers = malloc(count * sizeof(token_t *));
  if (token_pointers == NULL) {
    exit(1);
  }
  for (size_t i = 0; i < count; ++i) {
    token_t *token_pointer = malloc(sizeof(token_t));
    if (token_pointer == NULL) {
      exit(1);
    }

    // Simpler way to do it:
    *token_pointer = tokens[i];
    token_pointers[i] = token_pointer;

    // Manual way to do it:
    //  token_pointers[i] = token_pointer;
    //  token_pointers[i]->literal = tokens[i].literal;
    //  token_pointers[i]->column = tokens[i].column;
    //  token_pointers[i]->line = tokens[i].line;
  }
  return token_pointers;
}

void snek_zero_out(void *ptr, snek_object_kind_t kind) {
  switch (kind) {
  case INTEGER:
    ((snek_int_t *)ptr)->value = 0;
    break;
  case FLOAT:
    ((snek_float_t *)ptr)->value = 0;
    break;
  case BOOL:
    ((snek_bool_t *)ptr)->value = 0;
    break;
  }
}

void swap_ints(int *a, int *b) {
  int temp_b = *b;
  *b = *a;
  *a = temp_b;
}

void swap_strings(char **a, char **b) {
  char *temp = *b;
  *b = *a;
  *a = temp;
}

void swap(void *vp1, void *vp2, size_t size) {
  void *temp_buff = malloc(sizeof(size));
  if (temp_buff == NULL) {
    return;
  }

  // copy into the temp buffer:
  memcpy(temp_buff, vp1, size);
  // copy into vp1:
  memcpy(vp1, vp2, size);
  // use the temp_buff to copy vp1's original value into vp2:
  memcpy(vp2, temp_buff, size);

  free(temp_buff);
}
