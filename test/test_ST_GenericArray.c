/*
 * @file test_ST_GenericArray.c
 * @brief Testing code for ST_GenericArray
 */

#include "ST_GenericArray.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum ST_GenericArray_Status {
  ST_SUCCESS = 0,
  ST_ERR_INVALID_ARG,   // Null pointers, zero counts/sizes
  ST_ERR_OUT_OF_MEMORY, // malloc failed
  ST_ERR_OUT_OF_BOUND,  // index >= count
  ST_ERR_INVALID_ARRAY, // array is NULL or is_valid is false
  ST_ERR_INVALID_SIZE,  // buffer too small for 'get'
};

typedef enum ST_TestCodes {
  TEST_SUCCESS = 0,
  TEST_ERR_BYTES,  // ST_GenericArray copied data incorrectly
  TEST_ERR_INIT,   // ST_GenericArray initialized wrong
  TEST_ERR_UNSAFE, // ST_GenericArray exhibits unsafe behavior
} ST_TestCodes;

static inline ST_TestCodes is_bytes_same(const void *buf1, const void *buf2,
                                         size_t bufsize) {
  bool is_same = memcmp(buf1, buf2, bufsize);
  return is_same == 0 ? TEST_SUCCESS : TEST_ERR_BYTES;
}

size_t test_ST_GenericArray_create() {
  size_t failures = 0;

  // 1. Testing Valid Input

  typedef struct Vec2_d {
    double x;
    double y;
  } Vec2_d;

  Vec2_d vec_arr[3] = {(Vec2_d){.3, .5}, (Vec2_d){1.3, 0}, (Vec2_d){0., 0.}};

  size_t vec_arr_len = sizeof vec_arr / sizeof vec_arr[0];
  size_t vec_size = sizeof vec_arr[0];

  ST_GenericArray gen_vec_arr = {0};
  ST_GenericArray_Status status =
      ST_GenericArray_create(&gen_vec_arr, &vec_arr, vec_arr_len, vec_size);

  switch (status) {
  case ST_SUCCESS: {
    ST_TestCodes test_status =
        is_bytes_same(gen_vec_arr.items, vec_arr, sizeof vec_arr);

    switch (test_status) {
    case TEST_ERR_BYTES:
      ++failures;
      printf("ST_GenericArray: failed to allocate bytes properly from a valid "
             "input\n");
      break;
    default:
      break;
    }
    break;
  }
  default:
    ++failures;
    printf("ST_GenericArray: failed to create from a valid input\n");
    break;
  }

  ST_GenericArray_destroy(&gen_vec_arr);

  // 2. Testing Invalid Input

  // a. Preallocated array
  ST_GenericArray pre_arr;
  pre_arr.is_valid = true;
  pre_arr.items = NULL;
  pre_arr.count = 0;
  pre_arr.item_size = 0;
  status = ST_GenericArray_create(&pre_arr, &vec_arr, vec_arr_len, vec_size);
  if (status != ST_ERR_INVALID_ARRAY) {
    ++failures;
    printf("ST_GenericArray: expected ST_ERR_INVALID_ARRAY for preallocated "
           "array, got %d\n",
           status);
  }

  // b. Null source
  gen_vec_arr.is_valid = false;
  gen_vec_arr.items = NULL;
  status = ST_GenericArray_create(&gen_vec_arr, NULL, vec_arr_len, vec_size);
  if (status != ST_ERR_INVALID_ARG) {
    ++failures;
    printf("ST_GenericArray: expected ST_ERR_INVALID_ARG for null source, got "
           "%d\n",
           status);
  }

  // c. Zero length source
  gen_vec_arr.is_valid = false;
  gen_vec_arr.items = NULL;
  status = ST_GenericArray_create(&gen_vec_arr, &vec_arr, 0, vec_size);
  if (status != ST_ERR_INVALID_ARG) {
    ++failures;
    printf("ST_GenericArray: expected ST_ERR_INVALID_ARG for zero length "
           "source, got %d\n",
           status);
  }

  // d. Zero item_size source
  gen_vec_arr.is_valid = false;
  gen_vec_arr.items = NULL;
  status = ST_GenericArray_create(&gen_vec_arr, &vec_arr, vec_arr_len, 0);
  if (status != ST_ERR_INVALID_ARG) {
    ++failures;
    printf("ST_GenericArray: expected ST_ERR_INVALID_ARG for zero item_size "
           "source, got %d\n",
           status);
  }
  return failures;
}

size_t test_ST_GenericArray_destroy() {
  size_t failures = 0;

  typedef struct Vec2_d {
    double x;
    double y;
  } Vec2_d;
  Vec2_d vec_arr[3] = {(Vec2_d){.3, .5}, (Vec2_d){1.3, 0}, (Vec2_d){0., 0.}};
  ST_GenericArray arr;

  // 1. Valid array
  ST_GenericArray_create(&arr, &vec_arr, 3, sizeof(Vec2_d));
  if (ST_GenericArray_destroy(&arr) != ST_SUCCESS) {
    ++failures;
    printf("ST_GenericArray_destroy: failed on valid array\n");
  }

  // 2. Null pointer
  if (ST_GenericArray_destroy(NULL) != ST_SUCCESS) {
    ++failures;
    printf("ST_GenericArray_destroy: failed on null pointer\n");
  }

  // 3. Already destroyed array
  ST_GenericArray_create(&arr, &vec_arr, 3, sizeof(Vec2_d));
  ST_GenericArray_destroy(&arr);
  if (ST_GenericArray_destroy(&arr) != ST_SUCCESS) {
    ++failures;
    printf("ST_GenericArray_destroy: failed on already destroyed array\n");
  }

  return failures;
}

size_t test_ST_GenericArray_get() {
  size_t failures = 0;

  typedef struct Vec2_d {
    double x;
    double y;
  } Vec2_d;
  Vec2_d vec_arr[3] = {(Vec2_d){.3, .5}, (Vec2_d){1.3, 0}, (Vec2_d){0., 0.}};
  ST_GenericArray arr;
  ST_GenericArray_create(&arr, &vec_arr, 3, sizeof(Vec2_d));

  // 1. Valid get
  Vec2_d out_val;
  if (ST_GenericArray_get(&arr, 1, &out_val, sizeof(Vec2_d)) != ST_SUCCESS ||
      out_val.x != 1.3 || out_val.y != 0) {
    ++failures;
    printf("ST_GenericArray_get: failed on valid get\n");
  }

  // 2. Out of bounds index
  if (ST_GenericArray_get(&arr, 3, &out_val, sizeof(Vec2_d)) == ST_SUCCESS) {
    ++failures;
    printf("ST_GenericArray_get: failed to return error for out of bounds "
           "index\n");
  }

  // 3. Null out_value
  if (ST_GenericArray_get(&arr, 1, NULL, sizeof(Vec2_d)) !=
      ST_ERR_INVALID_ARG) {
    ++failures;
    printf("ST_GenericArray_get: failed to return ST_ERR_INVALID_ARG for null "
           "out_value\n");
  }

  // 4. Out_value_size too small
  if (ST_GenericArray_get(&arr, 1, &out_val, sizeof(Vec2_d) - 1) !=
      ST_ERR_INVALID_SIZE) {
    ++failures;
    printf("ST_GenericArray_get: failed to return ST_ERR_INVALID_SIZE for "
           "small out_value_size\n");
  }

  ST_GenericArray_destroy(&arr);
  return failures;
}

size_t test_ST_GenericArray_set() {
  size_t failures = 0;

  typedef struct Vec2_d {
    double x;
    double y;
  } Vec2_d;
  Vec2_d vec_arr[3] = {(Vec2_d){.3, .5}, (Vec2_d){1.3, 0}, (Vec2_d){0., 0.}};
  ST_GenericArray arr;
  ST_GenericArray_create(&arr, &vec_arr, 3, sizeof(Vec2_d));

  // 1. Valid set
  Vec2_d new_val = {5.0, 5.0};
  if (ST_GenericArray_set(&arr, 0, &new_val, sizeof(Vec2_d)) != ST_SUCCESS) {
    ++failures;
    printf("ST_GenericArray_set: failed on valid set\n");
  }

  Vec2_d out_val;
  ST_GenericArray_get(&arr, 0, &out_val, sizeof(Vec2_d));
  if (out_val.x != 5.0 || out_val.y != 5.0) {
    ++failures;
    printf("ST_GenericArray_set: failed to update value correctly\n");
  }

  // 2. Out of bounds index
  if (ST_GenericArray_set(&arr, 3, &new_val, sizeof(Vec2_d)) == ST_SUCCESS) {
    ++failures;
    printf("ST_GenericArray_set: failed to return error for out of bounds "
           "index\n");
  }

  // 3. Null set_value
  if (ST_GenericArray_set(&arr, 0, NULL, sizeof(Vec2_d)) !=
      ST_ERR_INVALID_ARG) {
    ++failures;
    printf("ST_GenericArray_set: failed to return ST_ERR_INVALID_ARG for null "
           "set_value\n");
  }

  // 4. Set_value_size mismatch
  if (ST_GenericArray_set(&arr, 0, &new_val, sizeof(Vec2_d) - 1) !=
      ST_ERR_INVALID_SIZE) {
    ++failures;
    printf("ST_GenericArray_set: failed to return ST_ERR_INVALID_SIZE for "
           "set_value_size mismatch\n");
  }

  ST_GenericArray_destroy(&arr);
  return failures;
}

int main(void) {
  printf("\n");

  size_t fail_create = test_ST_GenericArray_create();
  size_t fail_destroy = test_ST_GenericArray_destroy();
  size_t fail_get = test_ST_GenericArray_get();
  size_t fail_set = test_ST_GenericArray_set();
  size_t fail_total = fail_create + fail_destroy + fail_set + fail_get;

  if (fail_total) {
    printf("ST_GenericArray failed the tests\n");
    printf("ST_GenericArray_create: %zu failures\n", fail_create);
    printf("ST_GenericArray_destroy: %zu failures\n", fail_destroy);
    printf("ST_GenericArray_get: %zu failures\n", fail_get);
    printf("ST_GenericArray_set: %zu failures\n\n", fail_set);
  } else {
    printf("Congratulations! ST_GenericArray passed all tests!");
  }
}
