#include "safemem/safemem.h"
#include "errors.h"
#include "safe_exit.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

const char OUT_OF_MEMORY_MALLOC_ERROR_MESSAGE[] = "malloc fail - out of memory";
const char OUT_OF_MEMORY_REALLOC_ERROR_MESSAGE[] = "realloc fail - out of memory";
const char POINTER_REGISTRATION_ERROR_MESSAGE[] = "pointer registration failed";
const char POINTER_FREEING_ERROR_MESSAGE[] = "pointer freeing failed";
const char EMPTY_MEMORY_ALLOCATION_ERROR_MESSAGE[] = "trying to allocate 0 bytes of memory";

#ifdef SAFE_DEBUG
#define RETURN_WARN_UNREGISRATED(pointer, function_name)                                                     \
    if ((pointer) != NULL)                                                                                   \
        fprintf(stderr,                                                                                      \
                "%s: attempt an action on unregistered pointer %p, skiping.\n",                              \
                (function_name),                                                                             \
                (pointer)) return
#endif

#ifndef SAFE_DEBUG
#define RETURN_WARN_UNREGISRATED(pointer, function_name) return
#endif

struct DynamicPointerArray {
    void **content;
    size_t size;
};

static struct DynamicPointerArray ALLOCATED = {NULL, 0};

static size_t get_table_index(void *pointer) {
    for (size_t idx = 0; idx < ALLOCATED.size; ++idx)
        if (pointer == ALLOCATED.content[idx]) return idx;
    return SIZE_MAX;
}

static bool allocation_table_init(void) {
    ALLOCATED.content = malloc(sizeof(void *));
    if (ALLOCATED.content == NULL) return false;
    ++ALLOCATED.size;
    return true;
}

static bool allocation_table_resize(size_t new_size) {
    if (new_size == 0) return false;
    void *temp_pointer = realloc(ALLOCATED.content, sizeof(void *) * new_size);
    if (temp_pointer == NULL) return false;
    ALLOCATED.content = temp_pointer;
    ALLOCATED.size = new_size;
    return true;
}

static void allocation_table_remove(size_t index) {
    ALLOCATED.content[index] = ALLOCATED.content[ALLOCATED.size - 1];
    ALLOCATED.size = ALLOCATED.size - 1;
}

static void allocation_table_free(void) {
    free(ALLOCATED.content);
    ALLOCATED.content = NULL;
    ALLOCATED.size = 0;
}

static bool pointer_register(void *pointer) {
    if (ALLOCATED.content == NULL) {
        if (!allocation_table_init()) return false;
    } else if (!allocation_table_resize(ALLOCATED.size + 1)) return false;
    ALLOCATED.content[ALLOCATED.size - 1] = pointer;
    return true;
}

/* --- Public API --- */

bool is_safe(void *pointer) { return get_table_index(pointer) != SIZE_MAX; }

void *safe_allocate(size_t size) {
    if (size == 0) safe_exit_error(EMPTY_MEMORY_ALLOCATION_ERROR_MESSAGE, EMPTY_MEMORY_ALLOCATION_ERROR);
    void *pointer = malloc(size);
    if (pointer == NULL) safe_exit_error(OUT_OF_MEMORY_MALLOC_ERROR_MESSAGE, OUT_OF_MEMORY_ERROR);
    if (!pointer_register(pointer))
        safe_exit_error(POINTER_REGISTRATION_ERROR_MESSAGE, POINTER_REGISTRATION_ERROR);
    return pointer;
}

void *safe_reallocate(void *pointer, size_t size) {
    size_t pointer_index = get_table_index(pointer);
    if (pointer_index == SIZE_MAX) RETURN_WARN_UNREGISRATED(pointer, "safe_reallocate") NULL;
    if (size == 0) safe_exit_error(OUT_OF_MEMORY_MALLOC_ERROR_MESSAGE, OUT_OF_MEMORY_ERROR);
    void *reallocated_pointer = realloc(pointer, size);
    if (reallocated_pointer == NULL)
        safe_exit_error(OUT_OF_MEMORY_REALLOC_ERROR_MESSAGE, OUT_OF_MEMORY_ERROR);
    if (pointer != reallocated_pointer) ALLOCATED.content[pointer_index] = reallocated_pointer;
    return reallocated_pointer;
}

void safe_free(void *pointer) {
    size_t pointer_index = get_table_index(pointer);
    if (pointer_index == SIZE_MAX) RETURN_WARN_UNREGISRATED(pointer, "safe_free");
    allocation_table_remove(pointer_index);
    free(pointer);
}

void safe_free_all(void) {
    for (size_t idx = 0; idx < ALLOCATED.size; ++idx) {
        void *pointer = ALLOCATED.content[idx];
        ALLOCATED.content[idx] = NULL;
        free(pointer);
    }
    allocation_table_free();
}
