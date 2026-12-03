#include "generic_array.h"

#include <stdint.h>
#include <string.h>

//Helpers

// Returns the address of the item at index. Does no bounds checking.
static void *item_address(const GenericArray *arr, size_t index) {
  char *bytes = arr->items;                 // char * so we can step in bytes
  size_t offset = index * arr->item_size;
  return bytes + offset;
}

// Function Definitions

GenericArray GenericArray_create(const void *source_items, size_t count,
                                 size_t item_size) {
  GenericArray arr = {}; // Zero Initialization

  // Checking Invalid Args
  if (!source_items || count == 0 || item_size == 0)
    return arr;
  if (count > SIZE_MAX / item_size)
    return arr;

  // Allocating Memory
  size_t total_bytes = count * item_size;
  void *buf = malloc(total_bytes);

  if (!buf)
    return arr; // Handling NULL

  memcpy(buf, source_items, total_bytes); // Copy data into buf

  arr.items = buf;
  arr.count = count;
  arr.item_size = item_size;

  return arr;
}

void GenericArray_destroy(GenericArray *arr) {
  if (!arr)
    return; // Handling NULL arr

  free(arr->items); // Freeing memory

  // Reseting arr
  arr->items = NULL;
  arr->count = 0;
  arr->item_size = 0;
}

bool GenericArray_get(GenericArray *arr, size_t index, void *out_value) {
  if (!arr || !out_value || index >= arr->count)
    return false;

  // Location of the requested item inside the array (not a copy)
  void *item_ptr = item_address(arr, index);

  // Copy value from the given index of the array to out_value
  memcpy(out_value, item_ptr, arr->item_size);
  return true;
}

bool GenericArray_set(GenericArray *arr, size_t index, const void *value) {
  if (!arr || !value || index >= arr->count)
    return false;

  // Location in the array where the new value will be written
  void *item_ptr = item_address(arr, index);
  memcpy(item_ptr, value, arr -> item_size);
  return true;
}

