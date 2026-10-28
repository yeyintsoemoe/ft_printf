#include "ft_printf.h"

int	print_char(char c)
{
	return (write(1, &c, 1));
}

int	print_string(char *str)
{
	if (!str)
		return (write(1, "(null)", 6));
	return ((int)write (1, str, (int)ft_strlen(str)));
}

int	print_decimal(int i)
{
	char	*str;
	int		result;

	str = ft_itoa(i);
	if (!str)
		return (-1);
	result = (int)write(1, str, ft_strlen(str));
	free(str);
	return (result);
}
