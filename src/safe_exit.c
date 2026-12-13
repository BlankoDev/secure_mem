#include "safe_exit.h"
#include "safemem/safemem.h"
#include <stdlib.h>
#include <stdio.h>

const char ERROR_MESSAGE_FORMAT[] = "error [%d]: %s\n";

void safe_exit(int code) {
    safe_free_all();
    exit(code);
}

void safe_exit_error(const char message[], int code) {
    fprintf(stderr, ERROR_MESSAGE_FORMAT, code, message);
    safe_exit(code);
}

