#include "main.h"
#include <limits.h>

/**
 * print_char - prints a character
 * @args: arguments list
 *
 * Return: 1
 */
static int print_char(va_list args)
{
	char c = va_arg(args, int);

	write(1, &c, 1);
	return (1);
}

/**
 * print_string - prints a string
 * @args: arguments list
 *
 * Return: number of characters printed
 */
static int print_string(va_list args)
{
	char *str;
	int count = 0;

	str = va_arg(args, char *);
	if (str == NULL)
		str = "(null)";

	while (str[count] != '\0')
		count++;

	write(1, str, count);
	return (count);
}

/**
 * print_number - prints an integer
 * @args: arguments list
 *
 * Return: number of characters printed
 */
static int print_number(va_list args)
{
	int number = va_arg(args, int);
	int count = 0, i = 0;
	unsigned int n;
	char digits[sizeof(unsigned int) * CHAR_BIT];

	if (number < 0)
	{
		write(1, "-", 1);
		count++;
		n = (unsigned int)(-(number + 1)) + 1;
	}
	else
		n = (unsigned int)number;

	do {
		digits[i++] = (n % 10) + '0';
		n /= 10;
	} while (n > 0);

	while (i > 0)
	{
		i--;
		write(1, &digits[i], 1);
		count++;
	}

	return (count);
}

/**
 * print_format - handles conversion specifiers
 * @spec: conversion specifier
 * @args: arguments list
 *
 * Return: number of characters printed
 */
static int print_format(char spec, va_list args)
{
	if (spec == 'c')
		return (print_char(args));
	if (spec == 's')
		return (print_string(args));
	if (spec == 'd' || spec == 'i')
		return (print_number(args));
	if (spec == 'b')
		return (print_binary(args));
	if (spec == 'u')
		return (print_unsigned(args, 10, 0));
	if (spec == 'o')
		return (print_unsigned(args, 8, 0));
	if (spec == 'x')
		return (print_unsigned(args, 16, 0));
	if (spec == 'X')
		return (print_unsigned(args, 16, 1));
	if (spec == '%')
	{
		write(1, "%", 1);
		return (1);
	}

	write(1, "%", 1);
	write(1, &spec, 1);
	return (2);
}

/**
 * _printf - produces output according to a format
 * @format: format string
 *
 * Return: number of characters printed
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0;

	if (format == NULL)
		return (-1);

	va_start(args, format);

	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] == '%')
		{
			if (format[i + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}
			count += print_format(format[++i], args);
		}
		else
		{
			write(1, &format[i], 1);
			count++;
		}
	}

	va_end(args);
	return (count);
}
