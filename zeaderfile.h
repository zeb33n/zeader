#ifndef ZEADER_FILE
#define ZEADER_FILE

/////////////
// GENERAL //
/////////////

#ifndef ZEADER_ERR_HEADER
#define ZEADER_ERR_HEADER "Error"
#endif  // ZEADER_ERR_HEADER

#ifndef ZEADER_PRINT
#include <stdio.h>
#define ZEADER_PRINT(s) printf("%s\n", (s));
#endif  // ZEADER_PRINT

char ERROR_BUFF[1024] = "";

void set_error(const char* error) {
  int i = 0;
  while (ZEADER_ERR_HEADER[i] != '\0') {
    ERROR_BUFF[i] = ZEADER_ERR_HEADER[i];
    i++;
  }
  ERROR_BUFF[i++] = ':';
  ERROR_BUFF[i++] = ' ';
  int j = 0;
  while (error[j] != '\0') {
    ERROR_BUFF[i] = error[j];
    i++;
    j++;
  }
  ERROR_BUFF[i] = '\0';
}

void print_error() {
  ZEADER_PRINT(ERROR_BUFF);
}

////////////////////
// DYNAMIC ARRAYS //
////////////////////

#ifdef ZEADER_DYN

#ifndef ZEADER_MALLOC
#include <stdlib.h>
#define ZEADER_MALLOC(n) malloc((n))
#endif  // ZEADER_MALLOC

#ifndef ZEADER_FREE
#include <stdlib.h>
#define ZEADER_FREE(ptr) free((ptr))
#endif  // ZEADER_FREE

#ifndef ZEADER_REALLOC
#include <stdlib.h>
#define ZEADER_REALLOC(ptr, n) realloc((ptr), (n))
#endif  // ZEADER_REALLOC

#ifndef ZEADER_MEMCPY
#include <string.h>
#define ZEADER_MEMCPY(dest, src, n) memcpy((dest), (src), (n))
#endif  // ZEADER_MEMCPY

#ifndef NULL
#define NULL ((void*)0)
#endif  // NULL

void* zmemcpy(void* dest, const void* src, unsigned long n) {
  return ZEADER_MEMCPY(dest, src, n);
}

void* zmalloc(unsigned long n) {
  return ZEADER_MALLOC(n);
}

void zfree(void* ptr) {
  ZEADER_FREE(ptr);
}

void* zrealloc(void* ptr, unsigned long n) {
  return ZEADER_REALLOC(ptr, n);
}

typedef struct {
  size_t count;
  size_t capacity;
} ArrayData;

#define dyn_from_static(arr, n, new)                                 \
  do {                                                               \
    ArrayData* data = zmalloc(n * sizeof(*arr) + sizeof(ArrayData)); \
    data->count = n;                                                 \
    data->capacity = n;                                              \
    zmemcpy(data + 1, arr, n * sizeof(*arr));                        \
    new = (void*)(data + 1);                                         \
  } while (0)

#define dyn_from_null(arr)                                                    \
  do {                                                                        \
    if (arr == NULL) {                                                        \
      size_t capacity = 512 / sizeof(*arr);                                   \
      ArrayData* data = zmalloc(capacity * sizeof(*arr) + sizeof(ArrayData)); \
      data->count = 0;                                                        \
      data->capacity = capacity;                                              \
      arr = (void*)(data + 1);                                                \
    }                                                                         \
  } while (0)

#define dyn_append(arr, v)                                                   \
  do {                                                                       \
    dyn_from_null(arr);                                                      \
    ArrayData* data = (ArrayData*)arr - 1;                                   \
    if (data->count >= data->capacity) {                                     \
      data->capacity *= 2;                                                   \
      data =                                                                 \
          zrealloc(data, sizeof(*arr) * data->capacity + sizeof(ArrayData)); \
      arr = (void*)(data + 1);                                               \
    }                                                                        \
    arr[data->count++] = v;                                                  \
  } while (0)

#define dyn_free(arr) zfree((ArrayData*)arr - 1)

#define dyn_set_capacity(arr, n)                                             \
  do {                                                                       \
    dyn_from_null(arr);                                                      \
    ArrayData* data = (ArrayData*)arr - 1;                                   \
    data->capacity = n;                                                      \
    if (data->count > data->capacity) {                                      \
      set_error("resizing array would cause data loss");                     \
      dyn_free(arr);                                                         \
      arr = NULL;                                                            \
    } else {                                                                 \
      data =                                                                 \
          zrealloc(data, sizeof(*arr) * data->capacity + sizeof(ArrayData)); \
      arr = (void*)(data + 1);                                               \
    }                                                                        \
  } while (0)

#define dyn_rm(arr, index)                          \
  do {                                              \
    ArrayData* data = (ArrayData*)arr - 1;          \
    if (data->count == 0)                           \
      break;                                        \
    for (int i = index; i < data->count - 1; i++) { \
      arr[i] = arr[i + 1];                          \
    }                                               \
    data->count--;                                  \
  } while (0)

#define dyn_len(arr) ((ArrayData*)arr - 1)->count

#define dyn_iter(arr, i) \
  (unsigned long i = 0; i < ((ArrayData*)arr - 1)->count; i++)

#endif  // ZEADER_DYN

#endif  // ZEADER_FILE
