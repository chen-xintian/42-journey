/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_numeric.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:17:25 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:49 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	put_unsigned(unsigned long number, const char *base)
{
	char	buffer[PF_BUFFER_SIZE];
	char	*digits;

	digits = pf_utoa(number, base, buffer + PF_BUFFER_SIZE);
	return (pf_write(digits, buffer + PF_BUFFER_SIZE - digits));
}

int	handle_int(va_list *args)
{
	char			buffer[PF_BUFFER_SIZE];
	char			*digits;
	long			number;
	unsigned long	magnitude;

	number = va_arg(*args, int);
	magnitude = (unsigned long)number;
	if (number < 0)
		magnitude = -magnitude;
	digits = pf_utoa(magnitude, PF_DECIMAL, buffer + PF_BUFFER_SIZE);
	if (number < 0)
		*--digits = '-';
	return (pf_write(digits, buffer + PF_BUFFER_SIZE - digits));
}

int	handle_uint(va_list *args)
{
	return (put_unsigned(va_arg(*args, unsigned int), PF_DECIMAL));
}

int	handle_hex_lower(va_list *args)
{
	return (put_unsigned(va_arg(*args, unsigned int), PF_HEX_LOWER));
}

int	handle_hex_upper(va_list *args)
{
	return (put_unsigned(va_arg(*args, unsigned int), PF_HEX_UPPER));
}
