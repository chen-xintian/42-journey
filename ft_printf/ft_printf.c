/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 10:42:10 by chenx             #+#    #+#             */
/*   Updated: 2026/12/12 14:35:11 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	pf_is_length_modifier(char character)
{
	return (character == 'h' || character == 'l' || character == 'L'
		|| character == 'q' || character == 'j' || character == 'z'
		|| character == 't');
}

static int	pf_is_spec_char(char character)
{
	return (pf_is_digit(character) || pf_is_length_modifier(character)
		|| character == '-' || character == '+' || character == ' '
		|| character == '#' || character == '.');
}

static int	pf_text(const char *format, int *index)
{
	int	start;

	start = *index;
	while (format[*index] && format[*index] != '%')
		(*index)++;
	return (pf_write(format + start, *index - start));
}

static int	pf_convert(const char *format, int *index, va_list *args)
{
	int	lookahead;
	int	written;

	lookahead = *index + 1;
	while (pf_is_spec_char(format[lookahead]))
		lookahead++;
	if (!format[lookahead])
		return (-1);
	written = dispatch(format[*index + 1], args);
	if (written == PF_UNKNOWN)
	{
		(*index)++;
		return (pf_write("%", 1));
	}
	*index += 2;
	return (written);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		index;
	int		written;
	int		total;

	if (!format)
		return (-1);
	va_start(args, format);
	index = 0;
	total = 0;
	while (format[index])
	{
		if (format[index] == '%')
			written = pf_convert(format, &index, &args);
		else
			written = pf_text(format, &index);
		if (written < 0)
			return (va_end(args), -1);
		total += written;
	}
	va_end(args);
	return (total);
}
