#pragma once
#include <stddef.h>
#include <stdlib.h>

typedef struct Stack {
  size_t count;
  size_t capacity;
  void **data;
} stk_t;

stk_t *stack_new(size_t capacity);

void stack_push(stk_t *stack, void *obj);
void *stack_pop(stk_t *stack);

void stack_free(stk_t *stack);
void stack_remove_nulls(stk_t *stack);
