/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_numeric_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:50:52 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:47 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	put_hex(va_list *args, t_spec *spec, const char *base, int upper)
{
	char			buffer[PF_BUFFER_SIZE];
	char			*digits;
	unsigned int	number;
	const char		*prefix;

	number = va_arg(*args, unsigned int);
	digits = pf_utoa(number, base, buffer + PF_BUFFER_SIZE);
	prefix = "";
	if ((spec->hash) && number && upper)
		prefix = "0X";
	else if ((spec->hash) && number)
		prefix = "0x";
	return (pf_write_number(spec, prefix, digits,
			buffer + PF_BUFFER_SIZE - digits));
}

int	handle_int(va_list *args, t_spec *spec)
{
	char			buffer[PF_BUFFER_SIZE];
	char			*digits;
	long			number;
	unsigned long	magnitude;
	const char		*prefix;

	number = va_arg(*args, int);
	magnitude = (unsigned long)number;
	if (number < 0)
		magnitude = -magnitude;
	digits = pf_utoa(magnitude, PF_DECIMAL, buffer + PF_BUFFER_SIZE);
	prefix = "";
	if (number < 0)
		prefix = "-";
	else if (spec->plus)
		prefix = "+";
	else if (spec->space)
		prefix = " ";
	return (pf_write_number(spec, prefix, digits,
			buffer + PF_BUFFER_SIZE - digits));
}

int	handle_uint(va_list *args, t_spec *spec)
{
	char	buffer[PF_BUFFER_SIZE];
	char	*digits;

	digits = pf_utoa(va_arg(*args, unsigned int), PF_DECIMAL,
			buffer + PF_BUFFER_SIZE);
	return (pf_write_number(spec, "", digits,
			buffer + PF_BUFFER_SIZE - digits));
}

int	handle_hex_lower(va_list *args, t_spec *spec)
{
	return (put_hex(args, spec, PF_HEX_LOWER, 0));
}

int	handle_hex_upper(va_list *args, t_spec *spec)
{
	return (put_hex(args, spec, PF_HEX_UPPER, 1));
}
