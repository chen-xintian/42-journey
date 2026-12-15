/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handlers_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:51:02 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:51 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

size_t	pf_strlen(const char *string)
{
	size_t	length;

	length = 0;
	while (string[length])
		length++;
	return (length);
}

int	pf_write(const char *string, size_t length)
{
	if (write(1, string, length) != (ssize_t)length)
		return (-1);
	return ((int)length);
}

char	*pf_utoa(unsigned long number, const char *base, char *end)
{
	unsigned long	base_length;

	base_length = pf_strlen(base);
	*--end = base[number % base_length];
	number /= base_length;
	while (number)
	{
		*--end = base[number % base_length];
		number /= base_length;
	}
	return (end);
}

void	pf_accumulate(int *total, int written)
{
	if (written < 0 || *total < 0)
		*total = -1;
	else
		*total += written;
}

int	dispatch(char specifier, va_list *args, t_spec *spec)
{
	static const t_conv	table[] = {
	{'c', handle_char},
	{'s', handle_str},
	{'p', handle_ptr},
	{'d', handle_int},
	{'i', handle_int},
	{'u', handle_uint},
	{'x', handle_hex_lower},
	{'X', handle_hex_upper},
	{'%', handle_percent}
	};
	int					i;

	i = 0;
	while (i < 9)
	{
		if (table[i].specifier == specifier)
			return (table[i].handler(args, spec));
		i++;
	}
	return (PF_UNKNOWN);
}
