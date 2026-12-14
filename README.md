*This activity has been created as part of the 42 curriculum by mquaibl.*

# Get Next Line

## Description

`get_next_line` is a C function that reads one line at a time from a file descriptor. The goal of this activity is to understand file descriptors, buffered reading, static variables and dynamic memory management.

```c
char *get_next_line(int fd);
```

Each successful call returns a dynamically allocated, null-terminated string containing the next line, including its terminating `\n` when present. A final line without a newline is returned as it is. The function returns `NULL` when no data remains or an error occurs. The caller must free each returned line.

The implementation supports regular text files and standard input, uses a configurable `BUFFER_SIZE` (42 by default), and relies only on `read`, `malloc` and `free` as external functions.

## Instructions

### Compilation

A C compiler and a POSIX-compatible environment are required. No external library or installation is needed.

```sh
cc -Wall -Wextra -Werror -c get_next_line.c get_next_line_utils.c
```

To override the default buffer size:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=8 -c get_next_line.c get_next_line_utils.c
```

### Usage example

The project provides a function, not a standalone executable. Create a temporary test file named `main.c` with the following code:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    int     fd;
    char    *line;

    if (argc > 2)
        return (1);
    fd = STDIN_FILENO;
    if (argc == 2)
        fd = open(argv[1], O_RDONLY);
    if (fd < 0)
        return (1);
    line = get_next_line(fd);
    while (line)
    {
        fputs(line, stdout);
        free(line);
        line = get_next_line(fd);
    }
    if (argc == 2)
        close(fd);
    return (0);
}
```

Compile and run from the project directory:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=8 \
    get_next_line.c get_next_line_utils.c main.c -o gnl_test
printf 'ABC\nDEF\nGHI' > example.txt
./gnl_test example.txt
printf 'ABC\nDEF\nGHI' | ./gnl_test
```

Both runs print the three lines `ABC`, `DEF` and `GHI`, without adding a newline after `GHI`.

The test driver uses functions such as `open`, `close` and `fputs` only for testing. They are not used in the submitted implementation. Keep the temporary driver, executable, object files and test data out of the submission.

### Verification

Test empty files, consecutive newlines, a final line without a newline, long lines, standard input, invalid descriptors and repeated calls after EOF. Repeat with the default buffer size and with `-D BUFFER_SIZE=1`, `9999` and `10000000`.

```sh
norminette get_next_line.c get_next_line_utils.c get_next_line.h
valgrind --leak-check=full --show-leak-kinds=all ./gnl_test example.txt
```

## Algorithm

### Static stash and incremental reading

The implementation uses a local static pointer named `stash` to preserve unread bytes between calls. It is initially `NULL` and owns a dynamically allocated string when data remains.

1. **Fill:** `fill_stash` first checks the descriptor and buffer size. If the stash already contains a newline, it performs a defensive zero-byte `read` check without consuming data. Otherwise, it allocates a temporary buffer and reads chunks until a newline is found or EOF is reached. After each successful read, `append_text` appends the new bytes safely. The loop searches only the latest chunk for a newline, avoiding repeated searches through the entire accumulated text.
2. **Extract:** `extract_line` finds the first newline, calculates the line length, and creates an independent null-terminated copy. If no newline is present after a successful fill, it copies the remaining text. An empty stash produces `NULL`.
3. **Preserve:** `get_next_line` copies any bytes following the extracted line into a new `tail` using `append_text`. It releases the old stash and assigns the tail to the static pointer. If there are no remaining bytes, the stash becomes `NULL`.
4. **Return:** the caller receives ownership of the line and must free it. The next call resumes using the saved tail before reading more bytes.

For example, with `BUFFER_SIZE=8` and input `ABC\nDEF\nGHI`:

| Call | Returned line | Stash after return |
| --- | --- | --- |
| 1 | `ABC\n` | `DEF\n` |
| 2 | `DEF\n` | `NULL` |
| 3 | `GHI` | `NULL` |
| 4 | `NULL` | `NULL` |

The second call does not consume any additional file data.

### Function responsibilities

| Function | Responsibility |
| --- | --- |
| `get_next_line` | Coordinates reading, extraction, preservation and cleanup. |
| `fill_stash` | Reads and accumulates bytes until a line or EOF is available. |
| `append_text` | Allocates a combined string and replaces the old allocation only after success. |
| `extract_line` | Creates an independently allocated copy of the next line. |
| `text_len` | Calculates string length, treating `NULL` as length zero. |
| `find_newline` | Returns a borrowed pointer to the first newline, or `NULL`. |

### Memory management and error handling

`append_text` checks the allocation size for integer overflow and preserves the existing pointer if allocation fails. `fill_stash` releases its temporary buffer on completion or failure. The main function centralizes stash cleanup. If allocating the remaining text fails, it also frees the extracted line and returns `NULL`.

EOF is distinguished from a failed read internally: EOF can produce a final unterminated line, while a read error causes cleanup and a `NULL` return. A zero-byte read is only a defensive descriptor check; it is not a portable guarantee of descriptor validity and does not indicate EOF.

### Justification and complexity

This design was selected for its small number of functions, explicit memory ownership and clear separation of responsibilities. A static stash is necessary to retain bytes read beyond the current line without seeking backwards. Checking only newly read chunks reduces redundant newline searches during accumulation.

The implementation deliberately favors clarity over a geometric-growth buffer or a linked list. For a long line of `n` bytes and a fixed buffer size `B`, repeated concatenation can require approximately `O(n + n²/B)` copying work, which is quadratic for fixed `B`. Copying the remaining stash after returning a line also has a cost. Auxiliary heap storage for a single call is proportional to the accumulated data and read buffer; no entire-file preload is performed.

The mandatory implementation uses one static stash and is intended for sequential reading of one descriptor at a time. Interleaving descriptors is not supported. Binary input and changing the file associated with a descriptor before EOF are outside the behavior defined by Subject V1.3.

## Resources

- 42 Get Next Line subject, Version 1.3 (available through the 42 Intra).
- [Linux manual: read(2)](https://man7.org/linux/man-pages/man2/read.2.html) — buffered reading, return values and errors.
- [Linux manual: malloc(3) and free(3)](https://man7.org/linux/man-pages/man3/malloc.3.html) — dynamic allocation and cleanup.
- [C reference: storage duration](https://en.cppreference.com/w/c/language/storage_duration.html) — persistent local static state.
- [42 Norminette](https://github.com/42School/norminette) — coding style requirements.
- [Valgrind Memcheck manual](https://valgrind.org/docs/manual/mc-manual.html) — memory diagnostics.
- [GNU linker options](https://sourceware.org/binutils/docs/ld/Options.html) — `--wrap` for fault-injection tests.
- [junbuan/get_next_line](https://github.com/junbuan/get_next_line) — educational reference reviewed when comparing alternative implementations.

### AI usage

ChatGPT was used throughout the learning process to explain file descriptors, static storage, pointers and memory ownership; compare algorithms; generate progressive exercises; and review error paths and performance. It also generated the complete six-function reference implementation underlying the current source files, including the main function, helper functions and header, and assisted with compilation, functional testing, allocation/read fault injection and sanitizer-based testing. This README was drafted with ChatGPT based on the published implementation and Subject V1.3.

The AI-generated material is a learning reference. It does not replace personal understanding, peer review or the official evaluation, and no claim of official validation is made.
