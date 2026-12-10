*This activity has been created as part of the 42 curriculum by smarouf.*

# get_next_line

## Description

**get_next_line** is a C function that reads a file descriptor and returns its content **one line at a time**, each time it is called.

```c
char *get_next_line(int fd);
```

- Returns the line that has just been read, including the trailing `\n` if there is one (the last line of a file may not end with `\n`).
- Returns `NULL` when there is nothing more to read, or when an error occurs.
- Works on regular files as well as on standard input.
- The size of the reads is defined at compile time by the macro `BUFFER_SIZE`.

The goal of the project is to learn about:

- **static variables**, which keep data between two calls of the same function;
- **file descriptors** and the `read()` system call;
- **dynamic memory management** (`malloc` / `free`) and avoiding leaks, including on error paths;
- handling data that does not align with the buffer size (a line can be shorter or longer than `BUFFER_SIZE`).

Allowed external functions: `read`, `malloc`, `free`. The libft, `lseek()` and global variables are forbidden.

## Instructions

### Compilation

The function works with any positive `BUFFER_SIZE`, defined at compile time:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

If `BUFFER_SIZE` is not provided, the default value defined in `get_next_line.h` is used (`4`).

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

Reading from the standard input also works: use `fd = 0`.

### Files

| File | Role |
|------|------|
| `get_next_line.c` | `get_next_line()` and its static helpers (`ft_read_file`, `ft_extract_line`, `ft_update_save`, `ft_abort_read`) |
| `get_next_line_utils.c` | String helpers: `ft_strlen`, `ft_strchr`, `ft_strdup`, `ft_strlcpy`, `ft_strjoin_free` |
| `get_next_line.h` | Includes, `BUFFER_SIZE` default value and prototypes |

## Algorithm

### The problem

`read()` returns blocks of `BUFFER_SIZE` bytes that have nothing to do with the position of the `\n`. One read may contain half a line, exactly one line, or several lines. Whatever was read but not yet returned must therefore be **kept between two calls**. This is done with a single **static pointer**, `save` (the *stash*), which holds the unreturned remainder of the file.

### Steps of each call

`get_next_line(fd)` chains three steps:

1. **`ft_read_file`: fill the stash.**
   A buffer of `BUFFER_SIZE + 1` bytes is allocated (the extra byte is for the `'\0'`). While the stash does not contain a `'\n'` and `read()` has not returned 0, we read `BUFFER_SIZE` bytes, terminate the buffer with `'\0'`, and append it to the stash with `ft_strjoin_free` (which allocates the new string and frees the old one). If the stash already contains a `'\n'` from a previous call, `read()` is not called at all.
2. **`ft_extract_line`: build the line.**
   We count the characters up to and including the first `'\n'` (or up to the end of the stash if there is none), then copy them into a freshly allocated string. If the stash is empty, nothing is left to return and the function gives back `NULL`.
3. **`ft_update_save`: remove the returned line from the stash.**
   If there is nothing after the `'\n'` (or no `'\n'` at all, meaning end of file), the stash is freed and set to `NULL`. Otherwise, the remainder is duplicated with `ft_strdup`, and the old stash is freed.

### Error handling and memory

- If `fd < 0` or `BUFFER_SIZE <= 0`, the function returns `NULL` immediately.
- If `read()` fails (returns `-1`) or a `malloc` fails, `ft_abort_read` frees the temporary buffer and the stash, so the next call starts clean and nothing leaks.
- At the end of the file, the stash is freed as soon as the last line is returned: no memory remains allocated after the last call.

### Why this approach

- **A static stash** is the only way to remember the leftover between calls without global variables, which are forbidden.
- **Stopping the reading as soon as a `'\n'` is in the stash** respects the subject's rule: read as little as possible, never load the whole file. The function therefore also works on standard input, where the end of the data is not known in advance.
- **Appending to the stash in a loop** (instead of assuming a line fits in one buffer) makes the result correct for any `BUFFER_SIZE`.
- **The buffer is allocated with `malloc`** (heap) and not as a local array, so a huge `BUFFER_SIZE` such as 10000000 does not overflow the stack.
- **Separating the three steps** (read / extract / update) keeps each function short, with one responsibility, and makes the memory ownership easy to follow.

### Behavior depending on `BUFFER_SIZE`

| `BUFFER_SIZE` | Behavior |
|---------------|----------|
| `1` | Correct, but slow: one `read()` call per character, and the stash is re-scanned and re-allocated at each iteration. |
| `42`, `9999` | Correct: one read often brings several lines, and the remainder stays in the stash for the next calls. |
| `10000000` | Correct: the buffer is on the heap. A single read may bring a large part of the file into the stash, which is then consumed line by line. |

### Limits

- The stash is a single static variable: the function follows **one file descriptor at a time** (no bonus part in this version).
- Each append copies the whole stash (`ft_strjoin_free`), so a very long line combined with a very small `BUFFER_SIZE` costs more time (quadratic in the length of the line). This trade-off keeps the code simple and readable.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [File descriptor (Wikipedia)](https://en.wikipedia.org/wiki/File_descriptor)
- [Static variables in C (GeeksforGeeks)](https://www.geeksforgeeks.org/static-variables-in-c/)
- The get_next_line subject from the 42 curriculum

### Use of AI

- AI (Claude) was used as a **tutor** to explain concepts: static variables, file descriptors, how `read()` behaves, and memory diagrams.
- AI was used to help **structure and draft this README**, from the author's own code.
- The code of `get_next_line` (`get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`) was **written entirely by the author**, without AI-generated code.
- All the code was understood, tested and can be explained by the author.