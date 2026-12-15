/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:50:02 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:19 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	pf_text(const char *format, int *index)
{
	int	start;

	start = *index;
	while (format[*index] && format[*index] != '%')
		(*index)++;
	return (pf_write(format + start, *index - start));
}

static int	pf_write_raw_spec(const char *format, int start, int end)
{
	int	total;

	total = 0;
	while (start < end)
	{
		if (!pf_is_length_modifier(format[start]))
			pf_accumulate(&total, pf_write(format + start, 1));
		if (format[start] == '.' && !pf_is_digit(format[start + 1]))
			pf_accumulate(&total, pf_write("0", 1));
		start++;
	}
	pf_accumulate(&total, pf_write(format + end, 1));
	return (total);
}

static int	pf_convert(const char *format, int *index, va_list *args)
{
	t_spec	spec;
	int		start;
	int		written;

	start = *index;
	(*index)++;
	pf_parse_spec(format, index, &spec);
	if (!format[*index])
		return (-1);
	written = dispatch(format[*index], args, &spec);
	(*index)++;
	if (written == PF_UNKNOWN)
		return (pf_write_raw_spec(format, start, *index - 1));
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
