/*
 * @file ST_GenericArray.h
 * @brief Continguous, type-erased array with item-size metadata
 * */
 
#ifndef ST_GENERIC_ARRAY_H
#define ST_GENERIC_ARRAY_H
 
#include <stdbool.h>
#include <stdlib.h>

/*
 * @brief Error Codes for better error handling
 */
typedef enum {
  ST_SUCCESS = 0,
  ST_ERR_INVALID_ARG, // Null pointers, zero counts/sizes 
  ST_ERR_OUT_OF_MEMORY, // malloc failed 
  ST_ERR_OUT_OF_BOUND, // index >= count
  ST_ERR_INVALID_ARRAY, // array is NULL or is_valid is false 
  ST_ERR_INVALID_SIZE, // buffer too small for 'get' 
} ST_GenericArray_Status;
 
/*
 * @brief Contiguous array of items of uniform byte size.
 *
 * Stores a heap-allocated buffer ('items') of 'count' items, each 'item_size'
 * bytes wide. A flag checks whether the array is valid.
 * */
typedef struct ST_GenericArray {
  void *items;
  size_t count;
  size_t item_size;
  bool is_valid;
} ST_GenericArray;
 
// Create and Destroy
 
/*
 * @brief Allocates a ST_GenericArray and copies into it items from an existing
 * array
 *
 * @param ST_generic_array pointer to the array that needs to be filled
 * @param source_items Source contiguous items (must not be NULL)
 * @param count Number of items to copy (must be greater than 0)
 * @param item_size Size of items in bytes (must be greater than 0)
 * @return a 'is_valid' ST_GenericArray
 * */
ST_GenericArray_Status ST_GenericArray_create(ST_GenericArray *ST_generic_array, const void *source_array, size_t count,
                                  size_t item_size);
 
/*
 * @brief Releases memory owned by 'arr' and resets its state.
 *
 * Safe to call with a NULL pointer or an already destroyed array.
 *
 * @param arr Array handle to clean up.
 * @return void
 * */
ST_GenericArray_Status ST_GenericArray_destroy(ST_GenericArray *arr);
 
// Getters and Setters
 
/*
 * @brief Copies the item at 'index' into 'out_value'
 *
 * @param arr Source array (must not be NULL nor invalid)
 * @param index Zero-based item index (must be less than array count)
 * @param out_value Destination buffer of at least 'item_size' byte (must not be
 * Null)
 * @param out_value_size The size of the outvalue heap
 * @return 'true' if the item was copied, 'false' on invalid arguments
 * (out of bound index or improper out_value_size)
 * */
ST_GenericArray_Status ST_GenericArray_get(ST_GenericArray *arr, size_t index, void *out_value, size_t out_value_size);
 
/*
 * @brief Copies 'item_size' bytes from 'value' into slot 'index'.
 *
 * @param arr Target array (must not be NULL nor invalid)
 * @param index Zero-based item index (must be less than item count)
 * @param set_value Pointer to source data of size 'item_size' (must not be NULL)
 * @param set_value_size The size of set_value -- for robustness more than anything
 * @return 'true' if item was written, 'false' on invalid argument or out of
 * range index
 * */
ST_GenericArray_Status ST_GenericArray_set(ST_GenericArray *ST_generic_array, size_t index, const void *set_value, size_t set_value_size);
 
#endif
