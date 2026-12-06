#include <limits.h>
#include <stdarg.h>
#include <stddef.h>
#include "main.h"

/**
 * _printf - Write formatted output to standard output.
 * @format: Format string containing text and conversion specifiers.
 *
 * Return: Number of bytes written, or -1 on error.
 */
int _printf(const char *format, ...)
{
	va_list args;
	int count = 0;
	int written;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	for (; *format != '\0'; format++)
	{
		if (*format != '%')
			written = print_char((unsigned char)*format);
		else if (format[1] == '\0')
			written = -1;
		else if (format[1] == 'c')
		{
			written = print_char((unsigned char)va_arg(args, int));
			format++;
		}
		else if (format[1] == 's')
		{
			written = print_string(va_arg(args, char *));
			format++;
		}
		else if (format[1] == 'd' || format[1] == 'i')
		{
			written = print_int(va_arg(args, int));
			format++;
		}
		else
		{
			written = print_char('%');
			if (format[1] == '%')
				format++;
		}
		if (written < 0 || written > INT_MAX - count)
			break;
		count += written;
	}
	va_end(args);
	return (*format == '\0' ? count : -1);
}
