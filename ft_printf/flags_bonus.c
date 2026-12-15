/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:49:55 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:15 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	pf_is_digit(char character)
{
	return (character >= '0' && character <= '9');
}

int	pf_is_length_modifier(char character)
{
	return (character == 'h' || character == 'l' || character == 'L'
		|| character == 'q' || character == 'j' || character == 'z'
		|| character == 't');
}

int	dispatch_flag(char symbol, t_spec *spec)
{
	static const t_flag	table[] = {
	{'-', handle_minus},
	{'0', handle_zero},
	{'+', handle_plus},
	{' ', handle_space},
	{'#', handle_hash}
	};
	int					i;

	i = 0;
	while (i < 5)
	{
		if (table[i].symbol == symbol)
			return (table[i].handler(spec));
		i++;
	}
	return (0);
}

static int	parse_number(const char *format, int *index)
{
	int	number;

	number = 0;
	while (pf_is_digit(format[*index]))
	{
		number = number * 10 + (format[*index] - '0');
		(*index)++;
	}
	return (number);
}

void	pf_parse_spec(const char *format, int *index, t_spec *spec)
{
	spec->minus = 0;
	spec->zero = 0;
	spec->plus = 0;
	spec->space = 0;
	spec->hash = 0;
	spec->precision = -1;
	while (dispatch_flag(format[*index], spec))
		(*index)++;
	spec->width = parse_number(format, index);
	if (format[*index] == '.')
	{
		(*index)++;
		spec->precision = parse_number(format, index);
	}
	while (pf_is_length_modifier(format[*index]))
		(*index)++;
}
