#include <stdio.h>
#include "main.h"

/**
 * check_count - Compare the actual and expected return values.
 * @actual: Value returned by _printf.
 * @expected: Expected number of bytes written.
 * @name: Name of the test case.
 *
 * Return: 0 on success or 1 on failure.
 */
static int check_count(int actual, int expected, const char *name)
{
	if (actual == expected)
		return (0);
	fprintf(stderr, "%s: expected %d, got %d\n", name, expected, actual);
	return (1);
}

/**
 * main - Exercise the Task 0 conversion specifiers.
 *
 * Return: 0 if all return counts match or 1 if any check fails.
 */
int main(void)
{
	int failures = 0;

	failures += check_count(_printf("ABC\n"), 4, "literal text");
	failures += check_count(_printf("%c\n", 'A'), 2, "character");
	failures += check_count(_printf("[%s]\n", "Wafa"), 7, "string");
	failures += check_count(_printf("100%%\n"), 5, "percent");
	failures += check_count(_printf("Hi %s! %c%%\n", "Wafa", 'A'), 12,
				 "mixed conversions");
	failures += check_count(_printf(""), 0, "empty format");
	failures += check_count(_printf("[%s]\n", ""), 3, "empty string");
	failures += check_count(_printf("%% %c\n", 'A'), 4,
				 "percent before character");
	if (failures == 0)
		fprintf(stderr, "All 8 return-count checks passed.\n");
	return (failures != 0);
}
