#include <limits.h>
#include <unistd.h>
#include "main.h"

/**
 * print_char - Write one byte to standard output.
 * @ch: Byte to write.
 *
 * Return: 1 on success, or -1 on error.
 */
int print_char(unsigned char ch)
{
	if (write(STDOUT_FILENO, &ch, 1) != 1)
		return (-1);
	return (1);
}

/**
 * print_string - Write a null-terminated string to standard output.
 * @str: String to write. A null pointer prints (null).
 *
 * Return: Number of bytes written, or -1 on error.
 */
int print_string(const char *str)
{
	int count = 0;

	if (str == NULL)
		str = "(null)";

	while (*str != '\0')
	{
		if (count == INT_MAX || print_char((unsigned char)*str) < 0)
			return (-1);
		count++;
		str++;
	}
	return (count);
}

/**
 * print_int - Write a signed decimal integer to standard output.
 * @value: Integer to write.
 *
 * Return: Number of bytes written, or -1 on error.
 */
int print_int(int value)
{
	char digits[sizeof(unsigned int) * CHAR_BIT];
	unsigned int magnitude = (unsigned int)value;
	int length = 0;
	int count = 0;

	if (value < 0)
	{
		if (print_char('-') < 0)
			return (-1);
		count = 1;
		/* Unsigned arithmetic keeps the magnitude of INT_MIN representable. */
		magnitude = 0U - magnitude;
	}

	do {
		digits[length] = '0' + magnitude % 10;
		length++;
		magnitude /= 10;
	} while (magnitude != 0);

	while (length > 0)
	{
		length--;
		if (print_char(digits[length]) < 0)
			return (-1);
		count++;
	}
	return (count);
}
