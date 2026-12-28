#include "../include/cir_buffer.h"
#include <stdint.h>

bool cir_buffer_init(CircularBuffer *cb, uint8_t *array, size_t size) {
  if (array == NULL || size < 2) {
    return false;
  }

  cb->buffer = array;
  cb->buffer_end = cb->buffer + size;
  cb->start = cb->buffer;
  cb->end = cb->buffer;

  return true;
}

bool push(CircularBuffer *cb, uint8_t v) {
  // Check if the buffer is full
  if (isFull(cb)) {
    return false;
  }

  *cb->end = v;
  cb->end++;
  // Check if it reaches the end.
  if (cb->end == cb->buffer_end) {
    cb->end = cb->buffer;
  }

  return true;
}

bool pop(CircularBuffer *cb, uint8_t *val) {
  // check if the buffer is empty
  if (isEmpty(cb)) {
    return false;
  }

  *val = *cb->start;
  cb->start++;

  // Checking if the Start reaches the buffer_end
  if (cb->start == cb->buffer_end) {
    cb->start = cb->buffer;
  }

  return true;
}

bool isFull(const CircularBuffer *cb) {
  uint8_t *next = cb->end + 1;
  if (next == cb->buffer_end) {
    next = cb->buffer;
  }

  return next == cb->start;
}

bool isEmpty(const CircularBuffer *cb) { return cb->end == cb->start; }

bool getSingleElement(CircularBuffer *cb, uint8_t *val, int i) {
  *val = *cb->start - i;
  return true;
}