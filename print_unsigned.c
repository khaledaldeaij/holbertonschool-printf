#include "main.h"
#include <limits.h>

/**
 * print_unsigned - prints an unsigned integer in a given base
 * @args: arguments list
 * @base: number base
 * @uppercase: use uppercase hexadecimal digits
 *
 * Return: number of characters printed
 */
int print_unsigned(va_list args, unsigned int base, int uppercase)
{
	unsigned int n = va_arg(args, unsigned int);
	char buffer[sizeof(unsigned int) * CHAR_BIT];
	const char *digits = "0123456789abcdef";
	int i = 0, count = 0;

	if (base < 2 || base > 16)
		return (-1);

	if (uppercase)
		digits = "0123456789ABCDEF";

	do {
		buffer[i++] = digits[n % base];
		n /= base;
	} while (n > 0);

	while (i > 0)
	{
		i--;
		write(1, &buffer[i], 1);
		count++;
	}

	return (count);
}
