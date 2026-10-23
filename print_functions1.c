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
