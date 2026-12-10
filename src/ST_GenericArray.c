/*
 * @file ST_GenericArray.c
 * @brief Implementation of ST_GenericArray.h
 */
#include "ST_GenericArray.h"

#include <stdint.h>
#include <string.h>

// Helpers

// Returns the address of the item at index. Does no bounds checking.
static void *item_address(const ST_GenericArray *ST_generic_array, size_t index) {
  char *bytes = ST_generic_array->items; // char * so we can step in bytes
  size_t offset = index * ST_generic_array->item_size;
  return bytes + offset;
}

static ST_GenericArray_Status
ST_GenericArray_is_available(const ST_GenericArray *ST_generic_array) {
  // 1. Check if the pointer is valid
  if (!ST_generic_array)
    return ST_ERR_INVALID_ARG;

  // 2. Check if the array is already initialized
  if (ST_generic_array->is_valid || ST_generic_array->items != nullptr)
    return ST_ERR_INVALID_ARRAY;

  return ST_SUCCESS;
}

static ST_GenericArray_Status ST_GenericArray_is_valid(const ST_GenericArray *ST_generic_array) {
  // 1. Check if the pointer is valid
  bool is_ST_generic_array_valid = (ST_generic_array != nullptr);
  if (!is_ST_generic_array_valid)
    return ST_ERR_INVALID_ARG;

  // 2. Access the pointer
  //    Check if the array is valid
  bool is_ST_generic_array_items_valid = (ST_generic_array->items != nullptr);
  bool is_ST_generic_array_is_valid = ST_generic_array->is_valid;

  if (!is_ST_generic_array_items_valid || !is_ST_generic_array_is_valid)
    return ST_ERR_INVALID_ARRAY;
  else
    return ST_SUCCESS;
}

static ST_GenericArray_Status
ST_GenericArray_is_valid_source(const void *source_array, size_t count, size_t item_size) {
  if (!source_array || !count || !item_size)
    return ST_ERR_INVALID_ARG;
  return ST_SUCCESS;
}

static ST_GenericArray_Status ST_GenericArray_is_get_value_valid(
    const ST_GenericArray *ST_generic_array, size_t index, void *out_value, size_t out_value_size
) {
  bool is_index_within_bound = (index < ST_generic_array->count);
  bool is_out_value_null = (out_value == nullptr);
  bool is_out_value_big_enough = (out_value_size >= ST_generic_array->item_size);

  if (!is_index_within_bound)
    return ST_ERR_INVALID_ARG;
  if (is_out_value_null)
    return ST_ERR_INVALID_ARG;
  if (!is_out_value_big_enough)
    return ST_ERR_INVALID_SIZE;

  return ST_SUCCESS;
}

static ST_GenericArray_Status ST_GenericArray_is_set_value_valid(
    const ST_GenericArray *ST_generic_array, size_t index, const void *set_value,
    size_t set_value_size
) {
  bool is_index_within_bound = (index < ST_generic_array->count);
  bool is_set_value_null = (set_value == nullptr);
  bool is_set_value_big_enough = (set_value_size == ST_generic_array->item_size);

  if (!is_index_within_bound)
    return ST_ERR_INVALID_ARG;
  if (is_set_value_null)
    return ST_ERR_INVALID_ARG;
  if (!is_set_value_big_enough)
    return ST_ERR_INVALID_SIZE;

  return ST_SUCCESS;
}

ST_GenericArray_Status ST_GenericArray_create(
    ST_GenericArray *ST_generic_array, const void *source_array, size_t count, size_t item_size
) {
  // 1. Check if array is valid for initialization
  ST_GenericArray_Status availability_status = ST_GenericArray_is_available(ST_generic_array);
  if (availability_status != ST_SUCCESS)
    return availability_status;

  // 2. Check for invalid arguments
  ST_GenericArray_Status source_status_code =
      ST_GenericArray_is_valid_source(source_array, count, item_size);
  if (source_status_code != ST_SUCCESS)
    return source_status_code;

  // 3. Handle overflow
  if (count > SIZE_MAX / item_size) return ST_ERR_INVALID_SIZE;

  // 4. Allocate memory on the heap
  size_t array_size = count * item_size;
  ST_generic_array->items = malloc(array_size);

  // 5. Handle malloc's return value
  if (!ST_generic_array->items)
    return ST_ERR_OUT_OF_MEMORY;

  // 6. Copy the data
  memcpy(ST_generic_array->items, source_array, array_size);

  // 7. Initialize the array
  ST_generic_array->count = count;
  ST_generic_array->item_size = item_size;
  ST_generic_array->is_valid = true;

  return ST_SUCCESS;
}

ST_GenericArray_Status ST_GenericArray_destroy(ST_GenericArray *ST_generic_array) {
  // 1. Handle Null Arrays
  if (!ST_generic_array)
    return ST_SUCCESS;

  // 2. Free the Memory
  free(ST_generic_array->items);

  // 3. Reset the ST_generic_array
  ST_generic_array->items = nullptr;
  ST_generic_array->count = 0;
  ST_generic_array->item_size = 0;
  ST_generic_array->is_valid = false;

  return ST_SUCCESS;
}

ST_GenericArray_Status ST_GenericArray_get(
    ST_GenericArray *ST_generic_array, size_t index, void *out_value, size_t out_value_size
) {
  // 1. Check if the array is valid
  ST_GenericArray_Status array_status = ST_GenericArray_is_valid(ST_generic_array);
  if (array_status != ST_SUCCESS)
    return array_status;

  // 2. Check if the out_value is valid
  ST_GenericArray_Status out_value_status =
      ST_GenericArray_is_get_value_valid(ST_generic_array, index, out_value, out_value_size);
  if (out_value_status != ST_SUCCESS)
    return out_value_status;

  // 3. Locate the address of the required out_value
  void *item_ptr = item_address(ST_generic_array, index);

  // 4. Copy the return value into out_value
  memcpy(out_value, item_ptr, ST_generic_array->item_size);
  return ST_SUCCESS;
}

ST_GenericArray_Status ST_GenericArray_set(
    ST_GenericArray *ST_generic_array, size_t index, const void *set_value, size_t set_value_size
) {
  // 1. Check if the array is valid
  ST_GenericArray_Status array_status = ST_GenericArray_is_valid(ST_generic_array);
  if (array_status != ST_SUCCESS)
    return array_status;

  // 2. Handle invalid args
  // This is not completely robust
  // Can be faked using a set_value whose size is as big as the ST_generic_array->item_size
  ST_GenericArray_Status set_value_status =
      ST_GenericArray_is_set_value_valid(ST_generic_array, index, set_value, set_value_size);
  if (set_value_status != ST_SUCCESS)
    return set_value_status;

  // 3. Write the set_value at the requried location
  void *item_ptr = item_address(ST_generic_array, index);
  memcpy(item_ptr, set_value, ST_generic_array->item_size);

  return ST_SUCCESS;
}
