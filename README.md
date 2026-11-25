*This project has been created as part of the 42 curriculum by sojadiri.*

# get_next_line

## Description

**get_next_line** is a project from the 42 curriculum that consists of implementing a function capable of reading a file descriptor line by line.

The main goal is to develop a deeper understanding of file descriptors, file I/O, static variables, memory allocation, and buffer management in C.

The function reads from a file descriptor and returns one line at a time, including the terminating newline character (`\n`) when it exists. When the end of the file is reached, it returns the remaining content if there is any. Once everything has been read, it returns `NULL`.

The project also introduces the challenge of handling multiple file descriptors simultaneously while preserving the reading state of each one.

### Objectives

- Understand how `read()` works.
- Manage file descriptors and file positions.
- Understand static storage duration.
- Work with dynamic memory allocation.
- Handle memory cleanup and reading errors.
- Implement an efficient buffer management strategy.
- Handle multiple file descriptors independently.

## Instructions

### Compilation

The project does not include a `main()` function. You can create your own test file.

Compile the mandatory version:

```bash
cc -Wall -Wextra -Werror \
-D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c \
-o gnl
```

Compile the bonus version:

```bash
cc -Wall -Wextra -Werror \
-D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c \
-o gnl_bonus
```

`BUFFER_SIZE` determines the maximum number of bytes read during each call to `read()`.

If it is not specified during compilation, the header uses `1337` as the default value.

### Usage

Include the appropriate header:

```c
#include "get_next_line.h"
```

Example:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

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

Compile and execute:

```bash
./gnl
```

### Function Prototype

```c
char *get_next_line(int fd);
```

### Return Values

- A dynamically allocated string containing the next line.
- `NULL` when there is nothing more to read or when an error occurs.

The caller is responsible for freeing the returned string.

## Algorithm

### 1. General Approach

The algorithm uses a **persistent buffer and incremental string construction**.

Instead of reading the entire file into memory, it reads a limited number of bytes at a time using `read()`.

The algorithm searches for a newline character (`\n`) in the current buffer.

There are two possible situations:

**Case 1: A newline is found**

- Extract the characters from the current position until the newline.
- Append them to the current line.
- Include the newline character.
- Update the current buffer position.
- Return the completed line.

**Case 2: No newline is found**

- Extract all available bytes from the buffer.
- Append them to the current line.
- Read another chunk from the file descriptor.
- Repeat until a newline or EOF is encountered.

This approach allows the function to preserve unread bytes between successive calls.

### 2. Step-by-Step Algorithm

The implementation follows these steps:

1. Validate the file descriptor and `BUFFER_SIZE`.
2. Check whether the current buffer has been completely consumed.
3. If necessary, read another chunk using `read()`.
4. Search for a newline using `get_len_until_newline()`.
5. Calculate the required allocation size.
6. Allocate a new string and append the extracted bytes using `strjoin()`.
7. Update the current reading position.
8. Return the line when a newline is found.
9. Continue reading when no newline is found.
10. Handle EOF, reading errors, and allocation failures appropriately.

### 3. Visual Example

Assume:

```text
File content:

Hello
World
42
```

And:

```c
#define BUFFER_SIZE 8
```

The first call to `read()` retrieves:

```text
+----------------+
| H e l l o \n W |
+----------------+
```

The algorithm finds `\n` and returns:

```text
"Hello\n"
```

However, the character `W` is still available in the buffer.

The next call does not immediately execute `read()` again. Instead, it continues from the saved position:

```text
+----------------+
| H e l l o \n W |
+----------------+
                  ^
                  Current position
```

It then reads additional chunks until it finds the next newline.

This is the central idea behind the implementation: **preserve unread data instead of discarding it or reading it again.**

## Data Structures

### Mandatory Part: Static Structure

The mandatory implementation uses one static structure:

```c
typedef struct s_track
{
    char    buffer[BUFFER_SIZE];
    ssize_t pos;
    int     buff_has_newline;
    ssize_t bytes_read;
}   t_track;
```

The structure contains four members:

| Member             | Purpose                                                                            |
| ------------------ | ---------------------------------------------------------------------------------- |
| `buffer`           | Stores bytes retrieved by `read()`.                                                |
| `pos`              | Tracks the current reading position inside the buffer.                             |
| `buff_has_newline` | Indicates whether the current chunk contains a newline at the extraction boundary. |
| `bytes_read`       | Stores the number of bytes returned by `read()`.                                   |

The function maintains this structure using one static variable:

```c
static t_track st;
```

Because it is static, its contents persist between function calls.

This allows the function to remember unread bytes even after returning a line.

### Bonus Part: Static Array of Structures

For the bonus, the implementation uses a static array:

```c
static t_track st[1024];
```

Each array index represents a file descriptor.

For example:

```c
st[3];
st[5];
st[7];
```

Each entry maintains its own independent reading state.

The bonus structure is:

```c
typedef struct s_track
{
    char    *buffer;
    ssize_t pos;
    int     buff_has_newline;
    ssize_t bytes_read;
}   t_track;
```

Unlike the mandatory version, the buffer is dynamically allocated.

This allows each file descriptor to have its own buffer.

Conceptually:

```text
static t_track st[1024]

       |
       +---- st[3]
       |       buffer -> allocated memory
       |       pos
       |       buff_has_newline
       |       bytes_read
       |
       +---- st[5]
       |       buffer -> allocated memory
       |       pos
       |       buff_has_newline
       |       bytes_read
       |
       +---- st[7]
               buffer -> allocated memory
               pos
       |       buff_has_newline
               bytes_read
```

When `get_next_line(fd)` is called, the implementation accesses `st[fd]`.

This ensures that reading from one file descriptor does not overwrite the buffer or position of another.

**Design choice:** A static array provides constant-time access to each file descriptor's state, with an upper limit of 1024 descriptors in this implementation.

## Memory Management

Memory management is an important part of this project.

The implementation uses `malloc()` to allocate strings dynamically as lines are constructed.

Every newly constructed line contains:

- The previously accumulated content.
- The newly extracted bytes.
- Space for the terminating null character (`\0`).

The previous allocation is freed after its contents have been copied into the new allocation.

### Memory Cleanup

The implementation handles the following situations:

- **Successful line extraction:** The allocated line is returned to the caller, who must free it.
- **EOF:** The internal buffer is freed, and any remaining line is returned.
- **Read error:** The internal buffer and partially constructed line are freed.
- **Allocation failure:** The previously allocated line and internal buffer are freed.

For the bonus, cleanup is performed independently for the corresponding file descriptor.

## Error Handling

The implementation checks:

- Negative file descriptors.
- Invalid `BUFFER_SIZE` values.
- File descriptor indexes outside the supported array range.
- Failed memory allocations.
- Failed `read()` operations.
- End-of-file conditions.

The return value of `read()` is interpreted as follows:

| Return value      | Meaning                       |
| ----------------- | ----------------------------- |
| Greater than zero | Bytes were successfully read. |
| Zero              | End of file reached.          |
| `-1`              | Reading error.                |

EOF and reading errors are handled differently to ensure that partially constructed lines are not returned after a reading error.

## Project Structure

```text
get_next_line/
│
├── get_next_line.c
├── get_next_line.h
├── get_next_line_utils.c
│
├── get_next_line_bonus.c
├── get_next_line_bonus.h
├── get_next_line_utils_bonus.c
│
└── README.md
```

## Resources

### Documentation

- [read() — Linux Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [open() — Linux Manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [malloc() — Linux Manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [free() — Linux Manual](https://man7.org/linux/man-pages/man3/free.3.html)
- [Static Variables in C](https://en.cppreference.com/w/c/language/static_storage_duration.html)
- [File Descriptors — Linux Manual](https://man7.org/linux/man-pages/man2/open.2.html)

### AI Usage

AI tools, including ChatGPT, were used as learning and review assistants during this project.

They were used for:

- Understanding the behavior of `read()` and file descriptors.
- Learning about static variables and persistent buffer management.
- Understanding memory allocation and memory cleanup.
- Reviewing the implementation and identifying potential edge cases.
- Improving the understanding of the algorithm and its complexity.

AI assistance was used for explanations, conceptual guidance, and code review. The implementation was developed and refined by the student.

---

**Author:** [sojadiri](https://github.com/sjadiri-codes)

**School:** 1337 Coding School

**Project:** get_next_line
