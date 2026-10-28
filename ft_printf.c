#include "ft_printf.h"

static int	convert(char type, va_list *ap)
{
	int	count;
	int	result;

	count = 0;
	result = 0;
	if (type == 'c')
		result = print_char((char)va_arg(*ap, int));
	else if (type == 's')
		result = print_string(va_arg(*ap, char *));
	else if (type == 'p')
		result = print_address(va_arg(*ap, void *));
	else if (type == 'd' || type == 'i')
		result = print_decimal(va_arg(*ap, int));
	else if (type == 'u')
		result = print_unsigned_decimal(va_arg(*ap, unsigned int));
	else if (type == 'x' || type == 'X')
		result = print_hex(va_arg(*ap, unsigned int), type);
	// else if (type == '%')
	// 	result = print_percent_sign(va_arg(*ap, int));
	if (result < 0)
		return (-1);
	count += result;
	return (count);
}

static int	process(const char *format, va_list *ap)
{
	int	i;
	int	count;
	int	result;

	i = 0;
	count = 0;
	while (format[i])
	{
		if (format[i] == '%')
		{
			if (!format[i + 1])
				return (count);
			i++;
			result = convert(format[i], ap);
		}
		else
			result = print_char(format[i]);
		if (result < 0)
			return (-1);
		count += result;
		i++;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		result;

	if (!format)
		return (-1);
	va_start(ap, format);
	result = process(format, &ap);
	va_end(ap);
	return (result);
}
