# holbertonschool-printf

This is the starter for Task 0 of the Holberton School C integration project.
The `_printf` function will write formatted output to standard output and
return the number of bytes written on success.

## Task 0 conversions

| Conversion | Output |
| --- | --- |
| `%c` | One character |
| `%s` | A string up to its terminating null byte |
| `%%` | One percent sign |

Ordinary characters in the format string are written as given.

## Example

```c
_printf("Hi %s! %c%%\n", "Wafa", 'A');
```

The call prints `Hi Wafa! A%` followed by a newline and returns `12`.

## Project files

| File | Purpose |
| --- | --- |
| `main.h` | Function declarations and an include guard |
| `_printf.c` | Format parsing and argument handling, to be implemented |
| `output.c` | Character and string output helpers, to be implemented |
| `test/main.c` | Task 0 smoke tests |

The implementation uses `write` for output and the `<stdarg.h>` macros
to read the variable arguments.

## Run the tests

After implementing `_printf.c` and `output.c`, run these commands from the
project directory.

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format \
    -I. *.c test/main.c -o /tmp/holberton-printf-test
/tmp/holberton-printf-test
```

The test program prints sample output and checks each call's return value.
