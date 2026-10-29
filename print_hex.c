#include "ft_printf.h"

static char	convert(unsigned long i, char type)
{
	char	c;
	int		digit;

	digit = i % 16;
	if (digit >= 10 && type == 'x')
		c = digit - 10 + 'a';
	else if (digit >= 10 && type == 'X')
		c = digit - 10 + 'A';
	else
		c = digit + '0';
	return (c);
}

static int	count_len(unsigned long i)
{
	int	count;

	count = 0;
	while (i >= 16)
	{
		count++;
		i /= 16;
	}
	count++;
	return (count);
}

int	print_hex(unsigned long i, char type)
{
	char	*str;
	int		count;
	int		result;
	int		a;

	count = count_len(i);
	str = malloc((count + 1) * sizeof(char));
	if (!str)
		return (-1);
	str[count] = '\0';
	a = 0;
	while (a < count)
	{
		str[count - a - 1] = convert(i, type);
		i /= 16;
		a++;
	}
	result = (int)write(1, str, count);
	free(str);
	return (result);
}

int	print_address(void *ptr)
{
	int	prefix;
	int	digits;

	if (!ptr)
		return (write(1, "(nil)", 5));
	prefix = write(1, "0x", 2);
	if (prefix < 0)
		return (-1);
	digits = print_hex((unsigned long)ptr, 'x');
	if (digits < 0)
		return (-1);
	return (prefix + digits);
}
