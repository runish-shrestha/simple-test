/*
 * @file generic_array.h
 * @brief Continguous, type-erased array with item-size metadata
 */

#ifndef GENERIC_ARRAY_H
#define GENERIC_ARRAY_H

#include <stdbool.h>
#include <stdlib.h>

/*
 * @brief Contiguous array of items of uniform byte size.
 *
 * Stores a heap-allocated buffer ('items') of 'count' items, each 'item_size' bytes wide.
 */
typedef struct GenericArray {
  void *items;
  size_t count;
  size_t item_size;
} GenericArray;

// Create and Destroy

/*
 * @brief Allocates a GenericArray and copies into it items from an existing
 * array
 *
 * @param source_items Source contiguous items (must not be NULL)
 * @param count Number of items to copy (must be greater than 0)
 * @param item_size Size of items in bytes (must be greater than 0)
 * @return a filled GenericArray if valid, otherwise an empty GenericArray if
 * invalid arguments
 */
GenericArray GenericArray_create(const void *source_items, size_t count,
                                 size_t item_size);

/*
 * @brief Releases memory owned by 'arr' and resets its state.
 *
 * Safe to call with a NULL pointer or an already destroyed array.
 *
 * @param arr Array handle to clean up.
 * @return void
 */
void GenericArray_destroy(GenericArray *arr);

// Getters and Setters

/*
 * @brief Copies the item at 'index' into 'out_value'
 *
 * @param arr Source array (must not be NULL)
 * @param index Zero-based item index (must be less than array count)
 * @param out_value Destination buffer of at least 'item_size' byte (must not be
 * Null)
 * @param return 'true' if the item was copied, 'false' on invalid arguments
 * or out of bound index
 */
bool GenericArray_get(GenericArray *arr, size_t index, void *out_value);

/*
 * @brief Copies 'item_size' bytes from 'value' into slot 'index'.
 *
 * @param arr Target array (must not be NULL)
 * @param index Zero-based item index (must be less than item count)
 * @param value Pointer to source data of size 'item_size' (must not be NULL)
 * @return 'true' if item was written, 'false' on invalid argument or out of
 * range index
 */
bool GenericArray_set(GenericArray *arr, size_t index, const void *value);

#endif
