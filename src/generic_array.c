#include "generic_array.h"

#include <stdint.h>
#include <string.h>

GenericArray GenericArray_create(const void *source_items, size_t count,
                                 size_t elem_size) {
  GenericArray arr = {}; // Zero Initialization

  // Checking Invalid Args
  if (!source_items || count == 0 || elem_size == 0)
    return arr;
  if (count > SIZE_MAX / elem_size)
    return arr;

  // Allocating Memory
  size_t total_bytes = count * elem_size;
  void *buf = malloc(total_bytes);

  if (!buf)
    return arr; // Handling NULL

  memcpy(buf, source_items, total_bytes); // Copy data into buf

  arr.items = buf;
  arr.count = count;
  arr.elem_size = elem_size;

  return arr;
}

void GenericArray_destroy(GenericArray *arr) {
  if (!arr)
    return; // Handling NULL arr

  free(arr->items); // Freeing memory

  // Reseting arr
  arr->items = NULL;
  arr->count = 0;
  arr->elem_size = 0;
}


