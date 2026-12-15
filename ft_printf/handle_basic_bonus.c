/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_basic_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:50:34 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:36 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	handle_char(va_list *args, t_spec *spec)
{
	char	character;
	t_field	field;

	character = (char)va_arg(*args, int);
	pf_field_init(&field, &character, 1);
	return (pf_write_field(spec, &field));
}

int	handle_str(va_list *args, t_spec *spec)
{
	char	*string;
	int		length;
	t_field	field;

	string = va_arg(*args, char *);
	if (!string && spec->precision >= 0 && spec->precision < 6)
		string = "";
	else if (!string)
		string = "(null)";
	length = (int)pf_strlen(string);
	if (spec->precision >= 0 && spec->precision < length)
		length = spec->precision;
	pf_field_init(&field, string, length);
	return (pf_write_field(spec, &field));
}

int	handle_percent(va_list *args, t_spec *spec)
{
	(void)args;
	(void)spec;
	return (pf_write("%", 1));
}

int	handle_ptr(va_list *args, t_spec *spec)
{
	char			buffer[PF_BUFFER_SIZE];
	char			*digits;
	unsigned long	address;
	const char		*prefix;
	t_field			field;

	address = (unsigned long)va_arg(*args, void *);
	if (!address)
	{
		pf_field_init(&field, "(nil)", 5);
		return (pf_write_field(spec, &field));
	}
	digits = pf_utoa(address, PF_HEX_LOWER, buffer + PF_BUFFER_SIZE);
	prefix = "0x";
	if (spec->plus)
		prefix = "+0x";
	else if (spec->space)
		prefix = " 0x";
	return (pf_write_number(spec, prefix, digits,
			buffer + PF_BUFFER_SIZE - digits));
}
