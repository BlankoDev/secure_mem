# safe_mem

`safe_mem` is a small C memory-allocation library that tracks allocations made through its API and frees them centrally. It wraps `malloc`, `realloc`, and `free`, and can also terminate the process safely if allocation or registration fails.

The library is built as `libsafemem.a` and exposes the header `safemem/safemem.h`.

## Features

- Track allocations in a process-wide pointer table
- Allocate and reallocate memory through `safe_allocate` and `safe_reallocate`
- Free individual pointers with `safe_free`
- Free every tracked pointer with `safe_free_all`
- Check whether a pointer is registered with `is_safe`
- Clean up tracked memory before exiting on an allocation error

Note : safe_mem **IS NOT** thread safe for now. Use it in multithreaded projects at your own risks.

## Requirements

- A C11 compiler
- `make`
- `ar`

## Building

Build the debug library:

```sh
make
```

Build the release library and source package:

```sh
make release
```

The build products are placed under `build/<mode>/`:

```text
build/
├── debug/
│   ├── include/safemem/safemem.h
│   └── lib/libsafemem.a
└── release/
    ├── include/safemem/safemem.h
    ├── lib/libsafemem.a
    └── safemem.tar.gz
```

To remove generated build products:

```sh
make clean
```

## Installation

Install the debug build to `/usr/local`:

```sh
make install
```

Install the release build:

```sh
make release
make MODE=release install
```

To install under a custom prefix:

```sh
make PREFIX=/opt/safemem install
```

The library and header are also installed separately as:

- Header: `/usr/local/include/safemem/safemem.h`
- Static library: `/usr/local/lib/libsafemem.a`

For a staged installation:

```sh
make DESTDIR=/tmp/stage PREFIX=/usr/local install
```

## Usage

Include the public header and link with `libsafemem.a`:

```c
#include <stdio.h>
#include <safemem/safemem.h>

int main(void) {
    int *values = safe_allocate(sizeof(int) * 4);

    for (int i = 0; i < 4; ++i) {
        values[i] = i;
    }

    printf("tracked: %s\n", is_safe(values) ? "yes" : "no");

    values = safe_reallocate(values, sizeof(int) * 8);
    safe_free(values);

    char *temporary = safe_allocate(64);
    safe_free_all();

    return 0;
}
```

Compile and run against an installed library:

```sh
cc -std=c11 -Wall -Wextra example.c -lsafemem -o example
./example
```

If compiling against a local build:

```sh
cc -std=c11 -Ibuild/debug/include example.c build/debug/lib/libsafemem.a -o example
```

## API

```c
bool is_safe(void *pointer);
```

Returns `true` when `pointer` is present in the allocation table.

```c
void *safe_allocate(size_t size);
```

Allocates memory and registers the returned pointer. Allocation or pointer-registration failure terminates the process after freeing all tracked allocations.

```c
void *safe_reallocate(void *pointer, size_t size);
```

Reallocates a pointer previously registered with `safe_allocate`. The allocation table is updated if `realloc` returns a new address.

```c
void safe_free(void *pointer);
```

Unregisters and frees a tracked pointer.

```c
void safe_free_all(void);
```

Frees all currently tracked allocations and resets the allocation table.

```c
void safe_exit(int code);
```

Frees all tracked allocations and exits with `code`.
See [`safe_exit`](src/safe_exit.c#L8).

```c
void safe_exit_error(const char message[], int code);
```

Prints an error to `stderr`, frees all tracked allocations, and exits with `code`.
See [`safe_exit_error`](src/safe_exit.c#L13).

## Error Codes

The library exits with one of these codes on relevant failure conditions:

| Code | Meaning |
|---|---|
| 10 | Out of memory |
| 11 | Pointer registration failed |
| 12 | Pointer freeing failed |
| 13 | Attempted to allocate zero bytes |

The exit behavior is implemented by:

- [`safe_exit`](src/safe_exit.c#L8) — frees all tracked allocations and exits with the supplied code.
- [`safe_exit_error`](src/safe_exit.c#L13) — prints an error in `error [code]: message` format, frees all tracked allocations, and exits.

Errors are written to `stderr` in the form:

```text
error [code]: message
```

Before exiting, `safe_exit_error` calls `safe_free_all`, so all allocations tracked at that point are released.

## Conventions

- Memory passed to `safe_reallocate` and `safe_free` should have been returned by `safe_allocate`.
- Call `safe_free_all` when shutting down or before process cleanup if the application tracks long-lived allocations.
- The allocation registry is process-wide and is not designed as a thread-safe allocator.
- The library manages only pointers registered through `safe_allocate`; it does not track ordinary `malloc`, `calloc`, or external allocations.

## License

MIT License. See [LICENCE](LICENCE).
