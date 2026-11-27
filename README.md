*This project has been created as part of the 42 curriculum by atouirta.*

# ft_printf

## Description

**ft_printf** is a C project that recreates a subset of the standard `printf()` function. Its main goal is to learn how **variadic functions** work and how to process different types of arguments using `va_list`, `va_start`, `va_arg`, and `va_end`.

The function writes formatted output to standard output and returns the number of characters printed. Unlike the original `printf()`, this implementation does not reproduce its internal output buffering.

The mandatory conversions are:

| Conversion | Description |
| --- | --- |
| `%c` | Print one character. |
| `%s` | Print a string. |
| `%p` | Print a pointer address in hexadecimal. |
| `%d` | Print a signed decimal integer. |
| `%i` | Print a signed decimal integer. |
| `%u` | Print an unsigned decimal integer. |
| `%x` | Print an unsigned integer in lowercase hexadecimal. |
| `%X` | Print an unsigned integer in uppercase hexadecimal. |
| `%%` | Print a literal percent sign. |

The implementation described here covers the **mandatory conversions**. Optional formatting flags, field width, and precision are not part of the uploaded `ft_printf.c` implementation.

## Instructions

### Compilation

From the root of the project, run:

```sh
make
```

The Makefile should compile with `cc -Wall -Wextra -Werror` and create the static library **`libftprintf.a`** at the repository root, using `ar`.

Other required Makefile targets:

```sh
make clean    # Remove object files
make fclean   # Remove object files and libftprintf.a
make re       # Rebuild the library from scratch
```

### Usage

Include the project header in a C file:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello, %s!\n", "42");
    ft_printf("Number: %d | Hex: %x\n", 42, 42);
    return (0);
}
```

Save this example as `main.c`, then compile and run it from the project root:

```sh
cc -Wall -Wextra -Werror main.c ./libftprintf.a -o test
./test
```

Expected output:

```text
Hello, 42!
Number: 42 | Hex: 2a
```

The function prototype is:

```c
int ft_printf(const char *fmt, ...);
```

## Algorithm and Data Structures

### Algorithm

The implementation uses a **single pass through the format string**:

1. Initialize a `va_list` with `va_start`, together with an index and a counter for printed characters.
2. Examine each character of the format string. An ordinary character is written directly to standard output using `write(1, ...)`, and the counter is increased.
3. When a `%` followed by another character is found, advance to the conversion character and call a dispatcher (`print`). The dispatcher selects the appropriate printing helper and obtains the next argument with `va_arg`, using the type required by that conversion.
4. Add the number of characters returned by the helper to the total count. At the end, call `va_end` and return the total.

**Why this approach?** A sequential scan follows the format string naturally and does not require creating a second formatted string. A dispatcher keeps conversion-specific behavior separate from the main loop, making the implementation easier to read and extend.

### Number conversion

The dispatcher calls `print_nbr_base` with a digit alphabet appropriate to the conversion:

- `"0123456789"` for decimal (`%d`, `%i`, `%u`).
- `"0123456789abcdef"` for lowercase hexadecimal (`%x`).
- `"0123456789ABCDEF"` for uppercase hexadecimal (`%X`).

This design reuses a base-conversion helper rather than writing separate functions for each numeric format. Pointer formatting is delegated to `print_ptr`.

### Data structures and state

This implementation does not need a linked list, tree, or output buffer. Its state is limited to:

- **`const char *fmt`**: the format string being scanned.
- **`va_list args`**: the state used to retrieve successive variadic arguments. The dispatcher receives a pointer to it so it can consume arguments from the same sequence.
- **`int i`**: the current position in the format string.
- **`int count`**: the running count of printed characters.

The `%c` conversion reads an `int` from `va_arg` because character arguments undergo default argument promotion in variadic function calls. The other conversions use matching types such as `char *`, `int`, `unsigned int`, and `void *`.

## Resources

### References

- [C formatted output — cppreference](https://en.cppreference.com/w/c/io/fprintf): format strings, conversions, and return values.
- [Variadic arguments — cppreference](https://en.cppreference.com/w/c/variadic): use of `va_list`, `va_start`, `va_arg`, and `va_end`.
- [stdarg(3) — Linux manual](https://man7.org/linux/man-pages/man3/stdarg.3.html): reference for variadic argument handling.
- [write(2) — Linux manual](https://man7.org/linux/man-pages/man2/write.2.html): writing bytes to a file descriptor.
- **42 ft_printf subject (version 12.1)**: project requirements, allowed functions, and required conversions.

### AI usage

AI was used as a **learning and debugging aid** during the project:

- To clarify C variadic functions, argument types, and default argument promotions.
- To suggest test cases and edge cases for comparing `ft_printf` with standard `printf`.
