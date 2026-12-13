#ifndef SAFEMEM_H
#define SAFEMEM_H
#include <stdbool.h>
#include <stddef.h>

bool is_safe(void *pointer);

void *safe_allocate(size_t size);

void *safe_reallocate(void *pointer, size_t size);

void safe_free(void *pointer);

void safe_free_all(void);

void safe_exit(int code);

void safe_exit_error(const char message[], int code);

#endif
