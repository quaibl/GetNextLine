*This activity has been created as part of the 42 curriculum by mquaibl.*

# Get Next Line

## Description

`get_next_line` is a C function that reads one line at a time from a file descriptor. The goal of this activity is to understand file descriptors, buffered reading, static variables and dynamic memory management.

```c
char *get_next_line(int fd);
```

With the default separator, each successful call returns a dynamically allocated, null-terminated string containing the next line, including its terminating `\n` when present. A final line without a newline is returned as it is. The function returns `NULL` when no data remains or an error occurs. The caller must free each returned line.

The implementation supports regular text files and standard input, uses a configurable `BUFFER_SIZE` (42 by default), and relies only on `read`, `malloc` and `free` as external functions. The `SEPARATOR` macro allows a custom non-zero separator at compile time (newline by default).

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

### Quick testing — Original GNL, Macro and Function Parameter

Two test `main()` functions are kept inside block comments at the end of `get_next_line.c` for quick local testing. Both open `text.txt`, print each returned string between square brackets, free it, and close the file.

Remove the opening `/*` and closing `*/` of only the test block you need, including its `#include` lines. Keep the other block commented. No separate test source file is needed. After testing, put the comment markers back. The test functions use `open`, `close` and `printf` only for testing; these are not part of the submitted Get Next Line implementation.

#### Mode 1 — Original Get Next Line

Enable the first test `main()`, which calls `get_next_line(fd)`. The default separator is `\n` and the default buffer size is 42.

```sh
printf 'ABC\nDEF\nGHI' > text.txt
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c -o gnl_test
./gnl_test
```

Expected output (each newline is part of the returned string):

```text
[ABC
]
[DEF
]
[GHI]
```

To test a different buffer size, compile with `-D BUFFER_SIZE=4`.

#### Mode 2 — Custom separator using a macro (current implementation)

Keep the first test `main()` enabled. The header defines the default separator:

```c
# ifndef SEPARATOR
#  define SEPARATOR '\n'
# endif
```

To use a semicolon instead of a newline, compile with `-DSEPARATOR` as shown below. The double quotes keep the C character literal intact in the shell.

```sh
printf 'ABC;DEF;GHI' > text.txt
cc -Wall -Wextra -Werror -D BUFFER_SIZE=4 "-DSEPARATOR=';'" \
    get_next_line.c get_next_line_utils.c -o gnl_test
./gnl_test
```

Expected output:

```text
[ABC;]
[DEF;]
[GHI]
```

To use a comma, create input with `printf 'ABC,DEF,GHI' > text.txt` and recompile with `"-DSEPARATOR=','"` instead. No source code change is needed. The public function still takes only `fd`. The separator is selected at compile time. The null character `\0` is rejected.

#### Mode 3 — Custom separator using a function parameter (live coding practice)

This is a training modification, not the current function interface. Work on a temporary copy of the project. Disable the first test block and enable the second only after completing the changes below.

1. Update the four affected prototypes in `get_next_line.h`:

   ```c
   char        *get_next_line(int fd, char sep);
   const char  *find_separator(const char *s, char sep);
   int         fill_stash(int fd, char **stash, char sep);
   char        *extract_line(const char *stash, char sep);
   ```

2. Update the matching function definitions. In `find_separator`, replace both comparisons with `SEPARATOR` by comparisons with `sep`.
3. In `fill_stash`, use `find_separator(*stash, sep)` and `find_separator(buf, sep)`.
4. In `extract_line`, use `nl = find_separator(stash, sep);`.
5. In `get_next_line`, use `if (sep && fill_stash(fd, &stash, sep))` followed by `line = extract_line(stash, sep);`.
6. Keep `append_text`, `text_len`, the tail logic and memory cleanup unchanged. Keep all `\0` string terminators unchanged.

The second test block calls `get_next_line(fd, ';')` twice: before the loop and inside the loop. The caller chooses the separator. Use the same separator throughout a file read. The `SEPARATOR` macro is no longer needed by this training implementation.

```sh
printf 'ABC;DEF;GHI' > text.txt
cc -Wall -Wextra -Werror -D BUFFER_SIZE=4 \
    get_next_line.c get_next_line_utils.c -o gnl_test
./gnl_test
```

Expected output:

```text
[ABC;]
[DEF;]
[GHI]
```

To test another separator, change `';'` in both calls in the second test block and use matching input. The function itself accepts the separator at runtime; only this fixed test driver needs recompilation when its literal changes.

#### Extra tests for both custom separator methods

Use `;` as the selected separator. Create each input with `printf` and run `./gnl_test` again.

| Input in `text.txt` | Expected returned strings |
| --- | --- |
| `ABC;DEF;GHI` | `ABC;`, `DEF;`, `GHI` |
| `A;;B` | `A;`, `;`, `B` |
| `;;;` | `;`, `;`, `;` |
| `ABC;` | `ABC;` |
| `ABC` | `ABC` |
| Empty file | No output (`NULL`) |
| `A\nB;C` | `A\nB;`, `C` |

For example:

```sh
printf 'A;;B' > text.txt
./gnl_test
printf 'A\nB;C' > text.txt
./gnl_test
```

The newline in the last example is ordinary data when the separator is `;`. Repeat the tests with buffer sizes 1, 4, 8, 9999 and 10000000 by recompiling with the desired value.

While a test block is enabled and the executable has been built, check memory with:

```sh
valgrind --leak-check=full --show-leak-kinds=all ./gnl_test
```

The two test blocks read `text.txt` by default and take no command-line file argument. For standard input, follow the instructions below.

#### Testing standard input (stdin)

Use the same test `main()` functions. No extra source file is needed. In a temporary local copy, enable only the test block for your selected mode.

Replace this line in the enabled test block:

```c
fd = open("text.txt", O_RDONLY);
```

with:

```c
fd = STDIN_FILENO;
```

`STDIN_FILENO` is defined in `<unistd.h>`, already included through `get_next_line.h`. It is file descriptor 0. Remove `close(fd);` from the enabled test block because this test uses standard input instead of opening a file. Keep the rest of the test code unchanged.

**Original GNL (first test block):**

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=4 \
    get_next_line.c get_next_line_utils.c -o gnl_test
printf 'ABC\nDEF\nGHI' | ./gnl_test
```

Expected output:

```text
[ABC
]
[DEF
]
[GHI]
```

**Macro (first test block):**

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=4 "-DSEPARATOR=';'" \
    get_next_line.c get_next_line_utils.c -o gnl_test
printf 'ABC;DEF;GHI' | ./gnl_test
```

**Function Parameter (second test block, after applying Mode 3 with `';'`):**

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=4 \
    get_next_line.c get_next_line_utils.c -o gnl_test
printf 'ABC;DEF;GHI' | ./gnl_test
```

Both custom separator tests should print:

```text
[ABC;]
[DEF;]
[GHI]
```

You can also run `./gnl_test` and type input directly in the terminal. Press Ctrl+D at the start of an empty input line to signal EOF. With the newline separator, press Enter to finish a line.

To check memory while reading standard input (using the executable compiled for the original newline mode):

```sh
printf 'ABC\nDEF\nGHI' | valgrind --leak-check=full --show-leak-kinds=all ./gnl_test
```

After the stdin test, restore `fd = open("text.txt", O_RDONLY);` and `close(fd);` in the test block. Put the block comment markers back before submission.

After testing, restore the original one-argument interface if you practiced Mode 3, comment out both test functions, and run:

```sh
norminette get_next_line.c get_next_line_utils.c get_next_line.h
```

Keep temporary test data and executables out of the submission.

### Verification

Test empty files, consecutive newlines, a final line without a newline, long lines, standard input, invalid descriptors and repeated calls after EOF. Repeat with the default buffer size and with `-D BUFFER_SIZE=1`, `9999` and `10000000`.

With the original test block enabled in file-reading mode, prepare `text.txt` and compile as in Mode 1. Then check memory:

```sh
valgrind --leak-check=full --show-leak-kinds=all ./gnl_test
```

Restore the original function interface and both commented test blocks before checking the Norm:

```sh
norminette get_next_line.c get_next_line_utils.c get_next_line.h
```

## Algorithm

### Static stash and incremental reading

The implementation uses a local static pointer named `stash` to preserve unread bytes between calls. It is initially `NULL` and owns a dynamically allocated string when data remains.

1. **Fill:** `fill_stash` first checks the descriptor and buffer size. If the stash already contains the selected separator (newline by default), it performs a defensive zero-byte `read` check without consuming data. Otherwise, it allocates a temporary buffer and reads chunks until the separator is found or EOF is reached. After each successful read, `append_text` appends the new bytes safely. The loop searches only the latest chunk for the separator, avoiding repeated searches through the entire accumulated text.
2. **Extract:** `extract_line` finds the first separator, calculates the line length, and creates an independent null-terminated copy. If no separator is present after a successful fill, it copies the remaining text. An empty stash produces `NULL`.
3. **Preserve:** `get_next_line` copies any bytes following the extracted line into a new `tail` using `append_text`. It releases the old stash and assigns the tail to the static pointer. If there are no remaining bytes, the stash becomes `NULL`.
4. **Return:** the caller receives ownership of the line and must free it. The next call resumes using the saved tail before reading more bytes.

For example, with the default separator, `BUFFER_SIZE=8` and input `ABC\nDEF\nGHI`:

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
| `find_separator` | Returns a borrowed pointer to the first selected separator, or `NULL`. |

### Memory management and error handling

`append_text` checks the allocation size for integer overflow and preserves the existing pointer if allocation fails. `fill_stash` releases its temporary buffer on completion or failure. The main function rejects a zero separator and centralizes stash cleanup. If allocating the remaining text fails, it also frees the extracted line and returns `NULL`.

EOF is distinguished from a failed read internally: EOF can produce a final unterminated line, while a read error causes cleanup and a `NULL` return. A zero-byte read is only a defensive descriptor check; it is not a portable guarantee of descriptor validity and does not indicate EOF.

### Justification and complexity

This design was selected for its small number of functions, explicit memory ownership and clear separation of responsibilities. A static stash is necessary to retain bytes read beyond the current line without seeking backwards. Checking only newly read chunks reduces redundant separator searches during accumulation.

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

AI (ChatGPT) was used as a learning resource to understand programming concepts, generate and study the implementation examples used in the project’s source files, and assist in writing this README.
