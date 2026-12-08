#include "ST_GenericArray.h"

#include <stdlib.h>
#include <stdio.h>

size_t test_ST_GenericArray_create() {}

size_t test_ST_GenericArray_destroy() {}

size_t test_ST_GenericArray_get() {}

size_t test_ST_GenericArray_set() {}

int main(void) {
  size_t fail_create = test_ST_GenericArray_create();
  size_t fail_destroy = test_ST_GenericArray_destroy();
  size_t fail_get = test_ST_GenericArray_get();
  size_t fail_set = test_ST_GenericArray_set();
  size_t fail_total = fail_create + fail_destroy + fail_set + fail_get;

  if (fail_total) {
    printf("ST_GenericArray failed the tests\n");
    printf("ST_GenericArray_create: %zu failures",
            fail_create);
    printf("ST_GenericArray_destroy: %zu failures",
            fail_destroy);
    printf("ST_GenericArray_get: %zu failures",
            fail_get);
    printf("ST_GenericArray_set: %zu failures",
            fail_set);
  } else {
    printf("Congratulations! ST_GenericArray passed all tests!");
  }
}
