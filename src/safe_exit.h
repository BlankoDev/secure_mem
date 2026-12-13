#ifndef SAFEMEM_EXIT_H
#define SAFEMEM_EXIT_H

/* `code` (int), `message` (string) */
extern const char ERROR_MESSAGE_FORMAT[];

void safe_exit(int code);

void safe_exit_error(const char message[], int code);

#endif
