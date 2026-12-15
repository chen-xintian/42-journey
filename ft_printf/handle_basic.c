/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_basic.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:50:39 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:40 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	handle_char(va_list *args)
{
	char	character;

	character = (char)va_arg(*args, int);
	return (pf_write(&character, 1));
}

int	handle_str(va_list *args)
{
	char	*string;

	string = va_arg(*args, char *);
	if (!string)
		string = "(null)";
	return (pf_write(string, pf_strlen(string)));
}

int	handle_percent(va_list *args)
{
	(void)args;
	return (pf_write("%", 1));
}

int	handle_ptr(va_list *args)
{
	char			buffer[PF_BUFFER_SIZE];
	char			*digits;
	unsigned long	address;

	address = (unsigned long)va_arg(*args, void *);
	if (!address)
		return (pf_write("(nil)", 5));
	digits = pf_utoa(address, PF_HEX_LOWER, buffer + PF_BUFFER_SIZE);
	*--digits = 'x';
	*--digits = '0';
	return (pf_write(digits, buffer + PF_BUFFER_SIZE - digits));
}
