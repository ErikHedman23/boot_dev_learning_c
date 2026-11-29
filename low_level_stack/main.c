#include "stk.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  stk_t *ma_stack = stack_new(50);
  if (ma_stack->capacity == 50) {
    printf("Capacity: <%d>\n", (int)(ma_stack)->capacity);
    printf("Count: <%d>\n", (int)(ma_stack)->count);
    printf("data: <%zu>\n", sizeof(ma_stack->data));

    int sum_value = 1;
    stack_push(ma_stack, &sum_value);

    printf("Capacity now: <%d>\n", (int)(ma_stack)->capacity);
    printf("Count now: <%d>\n", (int)(ma_stack)->count);
    printf("ma_stack->data[ma_stack->count]: <%d>\n",
           *(int *)(ma_stack)->data[ma_stack->count - 1]);

    int sum_value2 = 2;
    stack_push(ma_stack, &sum_value2);

    printf("Capacity now: <%d>\n", (int)(ma_stack)->capacity);
    printf("Count now: <%d>\n", (int)(ma_stack)->count);
    printf("ma_stack->data[ma_stack->count]: <%d>\n",
           *(int *)(ma_stack)->data[ma_stack->count - 1]);

    printf("top of stack: <%d>\n", *(int *)stack_pop(ma_stack));
    printf("Count now: <%d>\n", (int)(ma_stack)->count);
    for (size_t i = 0; i < ma_stack->count; i++) {
      printf("data[i]: <%d>\n", *(int *)ma_stack->data[i]);
    }

    if (ma_stack->data[ma_stack->count] == NULL) {
      printf("The value has been successfully popped!\n");
    } else {
      exit(1);
    }

    stack_free(ma_stack);
  } else {
    perror("Error occurred!!");

    stack_free(ma_stack);

    exit(1);
  }
  return 0;
}

stk_t *stack_new(size_t capacity) {
  // allocate memory for new Stack struct on the heap:
  stk_t *stack_heap = malloc(sizeof(stk_t));
  if (stack_heap == NULL) {
    return NULL;
  }

  // initialize count to 0:
  stack_heap->count = 0;
  // initialize capacity to given capacity:
  stack_heap->capacity = capacity;
  // allocate enough memory for capacity number of void * pointers and assign it
  // to the `data` field:
  void **data_buff = malloc(sizeof(void *) * capacity);
  // if the allocation fails, free the stack struct and return NULL:
  if (data_buff == NULL) {
    free(stack_heap);
    return NULL;
  }

  stack_heap->data = data_buff;

  // return the stack struck:
  return stack_heap;
}

void stack_push(stk_t *stack, void *obj) {
  if (stack->count == stack->capacity) {
    size_t new_capacity = stack->capacity * 2;
    // reallocate the new capacity to the stack->data:
    void **temp = realloc(stack->data, new_capacity);
    // check if it fails. If it does, the capacity is not updated, so it remains
    // valid as it once was:
    if (stack->data == NULL) {
      exit(1);
    }

    // assign the reallocated memory to data:
    stack->data = temp;
    // re-assign the capacity to the new capacity:
    stack->capacity = new_capacity;
  }

  // assign the new obj to the index of the data array at the current count:
  stack->data[stack->count] = obj;
  // increase the count by 1:
  stack->count += 1;
}

void *stack_pop(stk_t *stack) {
  if (stack->count == 0) {
    return NULL;
  }
  stack->count--;
  void *popped = stack->data[stack->count];
  stack->data[stack->count] = NULL;
  return popped;
}

void stack_free(stk_t *stack) {
  if (stack == NULL) {
    return;
  }
  if (stack->data != NULL) {
    free(stack->data);
  }
  free(stack);
}

void scary_double_push(stk_t *s) {
  // first, push an int onto the stack using our stack_push function:
  int random_num = 1337;
  // push it onto the stack:
  stack_push(s, (void *)random_num);
  // allocate a new int on the heap:
  int *int_heap = malloc(sizeof(int));
  // assign the value of the int to 1024:
  *int_heap = 1024;
  // push the int* onto the stack:
  stack_push(s, int_heap);
}

void stack_push_multiple_types(stk_t *s) {
  float *float_heap = malloc(sizeof(float));
  *float_heap = 3.14;
  stack_push(s, float_heap);

  const char *sneklang = "Sneklang is blazingly slow!";
  size_t len = 28; // accounting for null terminator: \0, adding 1.
  char *char_heap = malloc(len * sizeof(char));
  strcpy(char_heap, sneklang);
  stack_push(s, char_heap);
}
