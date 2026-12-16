/*
 * @file test_ST_GenericArray.c
 * @brief Testing code for ST_GenericArray
 */

#include "ST_GenericArray.h"
#include "ST_ErrCodes.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static inline bool is_bytes_same(const void *buf1, const void *buf2, size_t bufsize) {
  bool is_same = memcmp(buf1, buf2, bufsize);
  return is_same;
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
  ST_Err_Status status = ST_GenericArray_create(&gen_vec_arr, &vec_arr, vec_arr_len, vec_size);

  if (status != ST_SUCCESS) {
    ++failures;
    printf(
        "ST_GenericArray: expected ST_SUCCESS for a valid array, got %s\n", ST_Err_to_str(status)
    );
  }

  if (!is_bytes_same(gen_vec_arr.items, vec_arr, sizeof vec_arr)) {
    ++failures;
    printf("ST_GenericArray: invalid copying of memory");
  }

  // 2. Testing Invalid Input

  // a. Preallocated array
  status = ST_GenericArray_create(&gen_vec_arr, &vec_arr, vec_arr_len, vec_size);
  if (status != ST_ERR_INVALID_ARRAY) {
    ++failures;
    printf("ST_GenericArray: expected ST_ERR_INVALID_ARRAY, got %s\n", ST_Err_to_str(status));
  }

  ST_GenericArray_destroy(&gen_vec_arr);

  // b. Invalid args
  int int_arr[0] = {};
  size_t int_arr_len = 0;

  ST_GenericArray gen_int_arr = {};
  status = ST_GenericArray_create(&gen_int_arr, &int_arr, int_arr_len, sizeof int_arr);

  if (status != ST_ERR_INVALID_ARG) {
    ++failures;
    printf("ST_GenericArray: expected ST_ERR_INVALID_ARG, got %s\n", ST_Err_to_str(status));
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
  ST_GenericArray gen_arr = {};
  ST_GenericArray_create(&gen_arr, &vec_arr, 3, sizeof(Vec2_d));

  // 1. Valid get
  Vec2_d out_val = {};
  ST_Err_Status status = ST_GenericArray_get(&gen_arr, 1, &out_val, sizeof(Vec2_d));
  if (status != ST_SUCCESS) {
    ++failures;
    printf(
        "ST_GenericArray_get: failed on valid get\nExpected ST_SUCCESS received %s\n",
        ST_Err_to_str(status)
    );
  }

  if (out_val.x != 1.3 || out_val.y != 0) {
    ++failures;
    printf(
        "ST_GenericArray_get: failed on valid get\nExpected out_val = {.x=1.3, .y=0.0} got out_val "
        "= {.x=%.1f, .y=%.1f}",
        out_val.x, out_val.y
    );
  }

  // 2. Out of bounds index
  status = ST_GenericArray_get(&gen_arr, 3, &out_val, sizeof(Vec2_d));
  if (status != ST_ERR_INVALID_ARG) {
    ++failures;
    printf(
        "ST_GenericArray_get: failed to return error for out of bounds index\nExpected "
        "ST_ERR_INVALID_ARG got %s\n",
        ST_Err_to_str(status)
    );
  }

  // 3. Null out_value
  status = ST_GenericArray_get(&gen_arr, 1, NULL, sizeof(Vec2_d));
  if (status != ST_ERR_INVALID_ARG) {
    ++failures;
    printf("ST_GenericArray_get: failed to return ST_ERR_INVALID_ARG for null out_value\nGot %s\n", 
           ST_Err_to_str(status));
  }

  // 4. Out_value_size too small
  if (ST_GenericArray_get(&gen_arr, 1, &out_val, sizeof(Vec2_d) - 1) != ST_ERR_INVALID_SIZE) {
    ++failures;
    printf("ST_GenericArray_get: failed to return ST_ERR_INVALID_SIZE for small out_value_size\n");
  }

  ST_GenericArray_destroy(&gen_arr);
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
    printf("ST_GenericArray_set: failed to return error for out of bounds index\n");
  }

  // 3. Null set_value
  if (ST_GenericArray_set(&arr, 0, NULL, sizeof(Vec2_d)) != ST_ERR_INVALID_ARG) {
    ++failures;
    printf("ST_GenericArray_set: failed to return ST_ERR_INVALID_ARG for null set_value\n");
  }

  // 4. Set_value_size mismatch
  if (ST_GenericArray_set(&arr, 0, &new_val, sizeof(Vec2_d) - 1) != ST_ERR_INVALID_SIZE) {
    ++failures;
    printf(
        "ST_GenericArray_set: failed to return ST_ERR_INVALID_SIZE for set_value_size mismatch\n"
    );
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
