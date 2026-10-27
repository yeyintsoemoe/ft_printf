#include "ft_printf.h"

static char convert(unsigned int i)
{
	char	c;
	int		digit;

	digit = i % 10;
	c = digit + '0';
	return (c);
}

static int count_len(unsigned int i)
{
	int	count;

	count = 0;
	while (i >= 10)
	{
		count++;
		i /= 10;
	}
	if (i >= 0 && i < 10)
		count++;
	return (count);
}

int	print_unsigned_decimal(unsigned int i)
{
	char	*str;
	int		count;
	int		result;

	count = count_len(i);
	str = malloc((count + 1) * sizeof(char));
	if (!str)
		return (-1);
	str[count] = '\0';
	while (count > 0)
	{
		count--;
		str[count] = convert(i);
		i /= 10;
	}
	result = (int)write(1, str, (int)ft_strlen(str));
	free(str);
	return (result);
}
