*This project has been created as part of the 42 curriculum by anzabane.*

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor **one line at a time**. Each call to `get_next_line(fd)` returns the next line (including the trailing `\n` when present), and returns `NULL` when there is nothing left to read or when an error occurs.

The goal of the project is to learn about:

- File descriptors and the `read()` system call
- `static` variables and persistent state between calls
- Dynamic memory management (`malloc` / `free`) and leak-free error handling
- Working with a configurable buffer size (`BUFFER_SIZE`)

### How it works

`read()` returns at most `BUFFER_SIZE` bytes, which may contain half a line or several lines. To handle this, the function keeps a `static` string (`svd`) that stores everything that has been read but not yet returned.

1. `read_svd` reads chunks of `BUFFER_SIZE` bytes and appends them to `svd` until a `\n` is found or EOF is reached.
2. `cut_line` splits `svd` into two parts: the line to return (up to and including `\n`) and the remainder, which becomes the new `svd`.
3. When `svd` is empty at EOF, it is freed and `NULL` is returned.

The buffer is allocated with `malloc` (not on the stack), so large values of `BUFFER_SIZE` do not cause a stack overflow. Every error path frees the allocated memory and resets the static pointer to `NULL`.

### Bonus

The bonus version handles **multiple file descriptors at the same time** without mixing their data. It replaces the single static pointer with a static array indexed by file descriptor:

```c
static char *svd[MAX_FD];
```

Each file descriptor keeps its own remainder, so you can alternate calls such as `get_next_line(3)`, `get_next_line(4)`, `get_next_line(3)` and always get the correct next line from each one. Requests with `fd < 0` or `fd >= MAX_FD` return `NULL`.

## Instructions

### Files

| Part | Files |
|---|---|
| Mandatory | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` |
| Bonus | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h` |

### Compilation

The buffer size is set at compile time with `-D BUFFER_SIZE=n`. If it is not provided, the header defines a default value (`42`).

```bash
# Mandatory
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c

# Bonus
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

### Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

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

The caller is responsible for freeing each returned line.

### Testing

Try different buffer sizes and edge cases, and check for leaks:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 *.c
cc -Wall -Wextra -Werror -D BUFFER_SIZE=10000000 *.c
valgrind --leak-check=full ./a.out file.txt
```

Suggested cases: empty file, file without a trailing `\n`, file made only of newlines, invalid fd (`-1`), closed fd, standard input, and (bonus) alternating reads between several files.

## Resources

- `man 2 read`, `man 2 open`, `man 2 close`
- `man 3 malloc`, `man 3 free`
- Valgrind documentation: https://valgrind.org/docs/manual/
- The 42 Norm (norminette)

### AI usage

AI was used as a learning and review tool: explaining concepts (file descriptors, offsets, static variables), The algorithm and the code were written by the author, who understands and can explain every part of them.