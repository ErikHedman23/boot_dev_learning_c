#include "heep.h"
#include <string.h>

int main(void) {
  char *greeting = get_full_greeting("Hello, my name is ", "Erik!", 40);
  printf("%s\n", greeting);
  free(greeting);

  char *greeting_2 =
      get_full_greeting_dynamic("Hello, my name is also ", "Erik!!");
  printf("%s\n", greeting_2);
  free(greeting_2);

  int *arr_int = allocate_scalar_array(20, 4);

  for (int i = 0; i < 20; i++) {
    printf("%d\n", arr_int[i]);
  }

  free(arr_int);

  return 0;
}

char *get_full_greeting(char *greeting, char *name, int size) {
  char *full_greeting = (char *)malloc(sizeof(char) * size);
  if (full_greeting == NULL) {
    return NULL;
  }

  snprintf(full_greeting, size, "%s %s", greeting, name);
  return full_greeting;
}

char *get_full_greeting_dynamic(char *greeting, char *name) {
  int count1 = strlen(greeting);
  int count2 = strlen(name);

  int size = count1 + 1 + count2 + 1;

  char *full_greeting = (char *)malloc(size * sizeof(char));
  if (full_greeting == NULL) {
    return NULL;
  }

  snprintf(full_greeting, size, "%s %s", greeting, name);
  return full_greeting;
}

int *allocate_scalar_array(int size, int multiplier) {
  int *arr = malloc(sizeof(int) * size);
  if (arr == NULL) {
    return NULL;
  }

  for (int i = 0; i < size; i++) {
    arr[i] = i * multiplier;
  }
  return arr;
}
