*This project has been created as part of the 42 curriculum by ymoe.*

# ft_printf

## Description

`ft_printf` is a recode of the C library function `printf()`. The goal is to learn how **variadic functions** work in C (<stdarg.h>) and how to structure code so it stays small, readable and easy to extend.

The project builds a static library, libftprintf.a, that contains:

int ft_printf(const char *format, ...);

It returns the number of characters printed, or -1 on error, like the original.

### Supported conversions

| Conversion | Output |
|---|---|
| `%c` | a single character |
| `%s` | a string |
| `%p` | a `void *` pointer in hexadecimal, prefixed with `0x` |
| `%d` / `%i` | a signed decimal integer |
| `%u` | an unsigned decimal integer |
| `%x` | an unsigned integer in lowercase hexadecimal |
| `%X` | an unsigned integer in uppercase hexadecimal |
| `%%` | a percent sign |

The original `printf()` buffer management is intentionally **not** implemented: every piece of output goes straight to `write(1, ...)`.

### Project layout

| File | Role |
|---|---|
| `ft_printf.c` | `ft_printf`, the format-string loop (`process`) and the dispatcher (`convert`) |
| `print_string.c` | `%c`, `%s`, `%d` / `%i` helpers |
| `print_uint.c` | `%u` helper |
| `print_hex.c` | `%x`, `%X` and `%p` helpers |
| `ft_printf.h` | prototypes and includes |
| `libft/` | copy of my libft (used for `ft_strlen`, `ft_itoa`) |
| `Makefile` | builds libft, then `libftprintf.a` with `ar` |

## Instructions

### Compilation

```sh
make          # builds libft, then libftprintf.a at the repository root
make clean    # removes object files (also cleans libft)
make fclean   # removes object files and libftprintf.a (also cleans libft)
make re       # fclean, then all
```

The Makefile compiles with `cc -Wall -Wextra -Werror` and creates the library with `ar rcs`.

### Usage

Include the header and link against the library:

```c
#include "ft_printf.h"

int main(void)
{
	int n;

	n = ft_printf("Hello %s, you are %d years old (0x%x)\n", "World", 42, 42);
	ft_printf("printed %d characters\n", n);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
./test
```
## Algorithm and data structures

### Reading the format string

`ft_printf` only does the variadic setup and teardown:

1. `va_start(ap, format)`
2. call `process(format, &ap)`
3. `va_end(ap)`
4. return the result

The loop lives in a separate function, `process`, so that `ft_printf` has **a single exit point** and `va_end` always runs, even when an error makes the loop stop early.

`process` walks the format string one character at a time. Each iteration produces exactly one `result`:

- a normal character is printed with `print_char`;
- a `%` consumes the next character and calls `convert`, the dispatcher.

`result` is added to a running `count`. If any result is `-1`, `process` stops and returns `-1`. A single index `i` is advanced in one place at the bottom of the loop.

### Dispatching

`convert` picks the helper that matches the conversion letter and reads the argument with the correct type:

| Conversion | `va_arg` type | Why |
|---|---|---|
| `%c` | `int` (cast to `char`) | `char` is promoted to `int` through `...` |
| `%s` | `char *` | |
| `%p` | `void *` | |
| `%d`, `%i` | `int` | |
| `%u`, `%x`, `%X` | `unsigned int` | reading the same bits as unsigned makes `-1` print as `4294967295` / `ffffffff`, like `printf` |

`%%` consumes no argument.

### Passing the argument list: `va_list *`

The `va_list` is passed to helpers **by pointer** (`va_list *ap`, read with `va_arg(*ap, type)`). Passing it by value hands the callee a copy on some platforms (for example arm64 macOS, where `va_list` is a plain `char *`), so the caller's position would not advance and `"%c%c"` could print the first argument twice. The pointer makes every function advance the same list, on every platform.

### Printing numbers

Number conversions share one idea: **count the digits, allocate a buffer of that size plus one, fill it from the last digit to the first, write it, free it.**

- Digit count: divide by the base until the number is below the base, counting one digit per step, plus one for the leading digit.
- Filling from the back solves the fact that `n % base` yields digits in reverse order, so no reversal step is needed.
- `%x`, `%X` and `%p` share one function, `print_hex`, which takes the number as `unsigned long` and a `type` (`'x'` or `'X'`) that selects lowercase or uppercase letters. An `unsigned int` widens into `unsigned long` without changing its value, so `%x` is unaffected, and `%p` can pass a 64-bit address without truncation.
- `%p` writes the `0x` prefix, then calls `print_hex`. A `NULL` pointer prints `(nil)`, matching glibc.
- `%d` / `%i` use `ft_itoa` from libft. `ft_itoa` stores the value in a `long` before negating it, because `-INT_MIN` does not fit in an `int`. The returned string is freed after it is written.
- `%u` uses its own unsigned digit loop, because `ft_itoa` takes an `int`, which cannot hold values above `INT_MAX`.

**Why a heap buffer instead of recursion?** A buffer lets each conversion produce its output with a single `write` call, so a failure is detected once and the return value is exactly the number of bytes written. The cost is a `malloc`/`free` pair per number, which is handled by returning `-1` if `malloc` fails and always freeing the buffer before returning.

### Error handling

Every print helper returns the number of characters written, or `-1`. The lowest-level helpers return `write`'s result directly, and each layer above passes `-1` upward unchanged, so a failed `write` or `malloc` reaches `ft_printf`'s caller without extra checks scattered through the code. A `NULL` format returns `-1`. A `NULL` `%s` argument is not an error: it prints `(null)`.

### Allowed functions

`malloc`, `free`, `write`, `va_start`, `va_arg`, `va_copy`, `va_end`, plus functions from my own libft.

## Resources

### References

- `man 3 printf` and `man 3 stdarg` — conversion behavior and the `va_*` macros
- `man 2 write` — return value and failure cases
- C standard (draft N1570), sections 7.16 (variable arguments) and 6.3.2.3 (pointer conversions)
- https://www.includehelp.com/c/working-with-hexadecimal-values-in-c-programming-language.aspx
- 42 Norm, for code style rules

### Use of AI

AI was used as a documentation, learning tool and review aid for this project. It helped
organize function groups, and
check that the compilation and Makefile instructions match the repository.

