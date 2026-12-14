#include <stdbool.h>
#include <stdio.h>

#define ZEADER_DYN

#include "zeaderfile.h"

bool is_array_equal(void* a, const void* b, unsigned long n) {
  for (int i = 0; i < n; i++) {
    if (((char*)a)[i] != ((char*)b)[i]) {
      return false;
    }
  }
  return true;
}

bool run_test(bool (*test)(), const char* name) {
  if (test()) {
    printf("%s \x1B[32mPASSED\x1B[0m\n", name);
    return true;
  }
  printf("%s \x1B[31mFAILED\x1B[0m\n", name);
  return false;
}

bool test_dyn_from_static() {
  int a[] = {420, 69, 57, 3};
  int* b = NULL;

  dyn_from_static(a, 4, b);
  bool out = is_array_equal(a, b, 4 * sizeof(int));
  dyn_free(b);
  return out;
}

bool test_dyn_from_null() {
  short* arr = NULL;
  dyn_from_null(arr);

  if (((ArrayData*)arr - 1)->capacity != 512 / sizeof(short) ) {
    dyn_free(arr);
    return false;
  }
  bool out = ((ArrayData*)arr - 1)->count == 0;
  dyn_free(arr);
  return out;
}

bool test_dyn_append() {
  double* arr = NULL;
  dyn_append(arr, 101.1);
  dyn_append(arr, 101.2);
  dyn_append(arr, 101.3);
  dyn_append(arr, 103.1);
  dyn_append(arr, 141.1);

  double target[] = {101.1, 101.2, 101.3, 103.1, 141.1};
  bool out = is_array_equal(arr, target, 5 * sizeof(double));
  dyn_free(arr);
  return out;
}

bool test_dyn_set_capacity() {
  int* arr = NULL;
  dyn_set_capacity(arr, 420);

  bool out = (((ArrayData*)arr -1)->capacity == 420) && arr != NULL;
  dyn_free(arr);
  return out;
}

bool test_dyn_set_capacity_err() {
  char static_arr[] = {1, 2, 3, 4, 5, 6, 7, 8};
  char* arr = NULL;
  dyn_from_static(static_arr, 8, arr);
  dyn_set_capacity(arr, 7);

  bool out = arr == NULL;
  return out;
}

bool test_dyn_rm() {
  char static_arr[] = {1, 2, 3, 4, 5, 6, 7, 8};
  char* arr = NULL;
  dyn_from_static(static_arr, 8, arr);
  dyn_rm(arr, 2);
  dyn_rm(arr, 2);

  char target[] = {1, 2, 5, 6, 7, 8};
  bool out = is_array_equal(arr, target, 6 * sizeof(char));
  dyn_free(arr);
  return out;
}

bool test_dyn_iter() {
  int static_arr[] = {69, 69, 69, 69, 69, 69, 69};
  int* arr = NULL;
  dyn_from_static(static_arr, 7, arr);

  for dyn_iter(arr, i) {
    if (arr[i] != 69) {
      return false;
    }
  }
  return true;
}


int main() {
  bool tests[] = {
    run_test(test_dyn_from_static, "test_dyn_from_static"),
    run_test(test_dyn_from_null, "test_dyn_from_null"),
    run_test(test_dyn_append, "test_dyn_append"),
    run_test(test_dyn_set_capacity, "test_dyn_set_capacity"),
    run_test(test_dyn_set_capacity_err, "test_dyn_set_capacity_err"),
    run_test(test_dyn_rm, "test_dyn_rm"),
    run_test(test_dyn_iter, "test_dyn_iter"),
  };
  int n_tests = 7;
  
  for (int i = 0; i < n_tests; i++) {
    if (!tests[i]) {
      return 69;
    }
  }
  
  return 0;
}
