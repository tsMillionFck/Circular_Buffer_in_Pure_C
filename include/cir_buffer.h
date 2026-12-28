#ifndef CIR_BUFFER_H
#define CIR_BUFFER_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define MAX_SIZE 9

typedef struct {
  // uint8_t = unsigned integer having 1 byte
  uint8_t *buffer;
  uint8_t *buffer_end;
  uint8_t *start; // Reading pointer
  uint8_t *end;   // Writing pointer

} CircularBuffer;

//**Function Prototypes

// Initialize the circular buffer
bool cir_buffer_init(CircularBuffer *cb, uint8_t *array, size_t size);

// Some helper function
bool isFull(const CircularBuffer *cb);
bool isEmpty(const CircularBuffer *cb);

// First In, First Out operations
bool push(CircularBuffer *cb, uint8_t v);
bool pop(CircularBuffer *cb, uint8_t *v);

// Some helper function
bool getSingleElement(CircularBuffer *cb, uint8_t *val, int i);

#endif /* CIR_BUFFER_C */
