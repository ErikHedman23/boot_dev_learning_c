#pragma once
#include <stddef.h>

typedef struct Stack {
  size_t count;    // number of elements in the stack
  size_t capacity; // number of elements the stack can hold before it needs to
                   // be resized in memory
  void **data;     // pointer to all the generic data
} stk_t;

stk_t *stack_new(size_t capacity);
void stack_push(stk_t *stack, void *obj);
void *stack_pop(stk_t *stack);
void stack_free(stk_t *stack);
void scary_double_push(stk_t *s);
void stack_push_multiple_types(stk_t *s);
