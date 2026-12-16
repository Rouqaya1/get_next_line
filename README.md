*This activity has been created as part of the 42 curriculum by rsiba*

get_next_line
42 School Project

# Description
The get_next_line project is part of the 42 curriculum.

The goal of this project is to create a function that reads a file descriptor line by line, returning one line at each call.

The function must handle different buffer sizes, manage memory correctly, and preserve the remaining content between successive calls.

# Objectives
Read a file descriptor one line at a time.
Handle different BUFFER_SIZE values.
Manage memory allocation and deallocation.
Handle end-of-file (EOF).
Understand static variables and file reading in C.

# Features
Reads one line per function call.
Supports custom BUFFER_SIZE.
Handles lines ending with \n.
Handles the last line even if it does not end with \n.
Returns NULL when there is nothing left to read or an error occurs.
Project Structure
text
get_next_line/
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line.h
└── README.md

# Algorithm and Technical Choices

The algorithm is based on reading data progressively from a file descriptor until a complete line is available.

The implementation uses a static variable called rest to preserve the data read from the file between successive calls.

The algorithm works in several steps:

Reading: The read() function reads up to BUFFER_SIZE bytes from the file descriptor and stores them in a temporary buffer.
Appending data: The newly read data is appended to rest using ft_join(). The ft_realloc() function allocates a larger memory area when necessary, copies the previous content and frees the old allocation.
Searching for a newline: The verify_rest() function checks whether the stored content contains a newline character (\n). If no newline is found, the algorithm continues reading.
Extracting a line: Once a newline is found, extract_line() allocates memory for the next line, copies the corresponding characters and adds the null terminator (\0).
Preserving remaining data: After extracting the line, the remaining content is moved to the beginning of rest. This allows the next call to continue reading without losing previously read data.
End of file: When read() returns 0, the algorithm checks whether any data remains. If so, it returns the last line, even if it does not end with a newline. Otherwise, it returns NULL.

This approach avoids reading the file one character at a time and allows the function to process data in blocks, depending on the selected BUFFER_SIZE.

# Compilation
Compile the project with:

### bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c


You can change the BUFFER_SIZE value depending on your needs.

# Usage
Include the header in your project:

c
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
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

# How It Works

The implementation is divided into several functions:

### Function Description
get_next_line	Main function that returns the next line.
read_loop	Handles successive reading operations.
read_buffer	Reads data from the file descriptor.
extract_line	Extracts one line and preserves the remaining content.
ft_join	Appends newly read data to the remaining content.
ft_realloc	Resizes allocated memory.
ft_strlen	Calculates string length.
verify_rest	Checks whether the remaining content contains a newline.
ft_free	Frees allocated memory and resets variables.
fin_fichier	Handles the end-of-file situation.

# Testing

The project should be tested with different situations:

Empty files.
Files containing a single line.
Files containing multiple lines.
Lines without a trailing newline.
Very long lines.
Different BUFFER_SIZE values.
Invalid file descriptors.

# Allowed Functions
read
malloc
free

# Author
rsiba
42 School Student
