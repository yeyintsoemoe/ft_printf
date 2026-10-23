#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include "libft/libft.h"

# include <stdio.h>

int ft_printf(const char *format, ...);

int	print_char(char c);
int	print_string(char *str);

#endif
