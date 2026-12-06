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
