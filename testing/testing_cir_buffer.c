#include "../include/cir_buffer.h"
#include <stdio.h>
#define SIZE 10
#define WRITE 5
#define READ 3

int main() {

  CircularBuffer cb;
  uint8_t arr[SIZE];
  if (cir_buffer_init(&cb, arr, SIZE)) {
    printf("Circuler Buffer has beed Initialized\n");
  } else {
    printf("Failed to Initialized the Circular Buffer(Either the arr is NULL "
           "or size is less then 2\n");
  }

  // Now testing the functionality of the Circular Buffer function
  // Writing Element
  for (uint8_t i = 0; i < WRITE; i++) {
    if (push(&cb, i)) {
      printf("Successfully added an Element: %d\n", i);
    } else {
      printf("Buffer Overflow could be the issue\n");
    }
  }
  // Reading Element

  for (uint8_t i = 0; i < READ; i++) {
    uint8_t val;
    if (pop(&cb, &val)) {
      printf("Successfully extracted the value: %d\n", val);
    } else {
      printf("Failed to read the value might be empty\n");
    }
  }

  // getting single element
  {
    uint8_t val;
    if (getSingleElement(&cb, &val, 1)) {
      printf("Successfulling got single element after %d step of start : %d", 1,
             val);
    }
  }

  return 0;
}