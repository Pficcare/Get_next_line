*This project has been created as part of the 42 curriculum by Pficcare*

# GET_NEXT_LINE

## Description

**get_next_line** is a 42 school project that challenges students to create a function that reads and returns a single line from a file descriptor. This project help us to understand the following points: file I/O operations, memory management, leaks management, the use of static variables in C programming and how to manage and handle issues and leaks when using static variables.

The function must read from any valid file descriptor and return one line at a time, regardless of the line length, while managing memory efficiently.

---

## Objectives

This project aims to develop several crucial programming skills:

- **Dynamic Memory Management**: Learn to allocate, manage, and free memory properly to avoid memory leaks
- **File Descriptors**: Understand how file descriptors work and how to read from them efficiently
- **Static Variables**: Master the use of static variables to maintain state between function calls
- **Buffer Management**: Implement efficient buffered reading to minimize system calls
- **Edge Cases Handling**: Deal with various scenarios like empty files, very long lines, EOF, and multiple file descriptors
- **Code Optimization**: Write clean, efficient, and norm-compliant code

---

## Function Prototype

```c
char *get_next_line(int fd);
```

### Parameters
- `fd`: The file descriptor to read from

### Return Value
- **Read line**: The function returns the line that was read, including the terminating `\n` character (except if EOF is reached and the line doesn't end with `\n`)
- **NULL**: Returned when there is nothing else to read or if an error occurred

---

## How It Works

### Core Concept
The function reads from a file descriptor using a buffer of size `BUFFER_SIZE` (defined at compilation). It stores what has been read in a static variable to preserve data between function calls, allowing it to return one line at a time even though it may read multiple lines in a single read operation.

### Behavior Details

1. **First Call**: Reads from the file descriptor into a buffer and stores everything read
2. **Line Extraction**: Extracts and returns the first line (up to and including `\n`)
3. **Subsequent Calls**: Uses the remaining data from the static variable, reading more only when needed
4. **EOF Handling**: Returns the last line without `\n` if the file doesn't end with a newline
5. **Error Handling**: Returns NULL on read errors or invalid file descriptors

### Reading Strategy
```
Buffer: "Hello\nWorld\nTest"
Call 1: Returns "Hello\n"       → Remaining: "World\nTest"
Call 2: Returns "World\n"       → Remaining: "Test"
Call 3: Returns "Test"          → Remaining: ""
Call 4: Returns NULL            → End of file
```

---

## Compilation

### Basic Compilation
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

### With Different Buffer Sizes
```bash
# Small buffer (stress test)
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c

# Medium buffer
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c

# Large buffer
cc -Wall -Wextra -Werror -D BUFFER_SIZE=100000 get_next_line.c get_next_line_utils.c
```

### Compilation Flags Explained
- `-Wall`: Enable all warnings
- `-Wextra`: Enable extra warnings
- `-Werror`: Treat warnings as errors
- `-D BUFFER_SIZE=n`: Define the buffer size macro at compile time

---

## Usage

### Example of a basic main structure

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
        return (1);
    
    while ((line = get_next_line(fd)) != NULL)
    {
        write(1, line, ft_strlen(line));
        free(line);
    }
    
    close(fd);
    return (0);
}
```
---

## Project Structure

```
get_next_line/
│
├── get_next_line.c          # Main function implementation
├── get_next_line_utils.c    # Helper functions (ft_strlen, ft_strchr, etc.)
├── get_next_line.h          # Header file with prototypes and includes
│
└── (test files)
    ├── main.c               # Your test main
    └── text.txt             # Sample text files for testing
```

### File Descriptions

**get_next_line.c**
- Contains the main `get_next_line` function
- Handles the core logic of reading and line extraction
- Manages the static variable

**get_next_line_utils.c**
- Contains helper functions needed by get_next_line
- Common functions: string length, string join, character search, etc.
- Must not use forbidden functions (libft functions are not allowed)

**get_next_line.h**
- Function prototypes
- Necessary includes (`<stdlib.h>`, `<unistd.h>`)
- Buffer size definition (if not defined at compilation)

---

## Technical Constraints

### Mandatory Requirements

1. **Function Behavior**
   - Must return one line at a time
   - Repeated calls should read the entire file
   - Must work with different BUFFER_SIZE values
   - Must handle files, stdin, and other file descriptors

2. **Memory Management**
   - No memory leaks allowed
   - All allocated memory must be properly freed
   - Must handle malloc failures gracefully

3. **Forbidden**
   - Global variables
   - Using libft (must reimplement needed functions)
   - Using `lseek()` function
   - Using your read buffer to store data between calls

4. **Allowed Functions**
   - `read`
   - `malloc`
   - `free`

5. **Code Standards**
   - Must comply with the 42 Norm
   - Norminette must pass without errors
   - Must compile with `-Wall -Wextra -Werror`

### Edge Cases to Handle

- Empty files
- Files with only one line
- Files without a final newline
- Very long lines (longer than BUFFER_SIZE)
- Very short lines (shorter than BUFFER_SIZE)
- Multiple consecutive newlines
- Binary files
- Invalid file descriptors
- Read errors
- BUFFER_SIZE = 1
- BUFFER_SIZE = 10000000

---

## Resources

### Understanding File I/O
- [File Descriptors in Unix](https://www.gnu.org/software/libc/manual/html_node/File-Descriptors.html)
- [Read System Call](https://man7.org/linux/man-pages/man2/read.2.html)
- [Understanding File I/O](https://www.geeksforgeeks.org/input-output-system-calls-c-create-open-close-read-write/)

### Static Variables
- [Static Variables in C](https://www.geeksforgeeks.org/static-variables-in-c/)
- [Storage Classes in C](https://www.tutorialspoint.com/cprogramming/c_storage_classes.htm)

### Memory Management
- [Dynamic Memory Allocation](https://www.geeksforgeeks.org/dynamic-memory-allocation-in-c-using-malloc-calloc-free-and-realloc/)
- [Valgrind Tutorial](https://valgrind.org/docs/manual/quick-start.html)

### Project Guides
- [42 Cursus - get_next_line Guide](https://harm-smits.github.io/42docs/projects/get_next_line)
- [get_next_line - Tips and Tricks](https://medium.com/@jraleman/get-next-line-42-fd-c4908228e96)

### Tester
1. **[Tripouille/gnlTester](https://github.com/Tripouille/gnlTester)**
   - Comprehensive test suite
   - Tests various BUFFER_SIZE values
   - Checks for memory leaks with valgrind

2. **[xicodomingues/francinette](https://github.com/xicodomingues/francinette)**
   - All-in-one tester for 42 projects
   - Includes get_next_line tests

3. **Manual Valgrind Testing**
   ```bash
   valgrind --leak-check=full --show-leak-kinds=all ./a.out
   ```

---

### LLM Usage
LLMs were used for:

- General guidance during project development, and learning concepts
- To create the structure of this README

**Developed by Pierre Ficcarelli at 42 School**