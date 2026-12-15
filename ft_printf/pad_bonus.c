/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pad_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:51:20 by chenx             #+#    #+#             */
/*   Updated: 2026/12/12 14:35:39 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	pf_write_repeat(char character, int count)
{
	char	chunk[PF_CHUNK_SIZE];
	int		i;
	int		chunk_length;
	int		total;

	i = 0;
	while (i < PF_CHUNK_SIZE)
		chunk[i++] = character;
	total = 0;
	while (count > 0)
	{
		chunk_length = count;
		if (chunk_length > PF_CHUNK_SIZE)
			chunk_length = PF_CHUNK_SIZE;
		if (pf_write(chunk, chunk_length) < 0)
			return (-1);
		total += chunk_length;
		count -= chunk_length;
	}
	return (total);
}

void	pf_field_init(t_field *field, const char *body, int body_len)
{
	field->prefix = "";
	field->prefix_len = 0;
	field->zero_count = 0;
	field->body = body;
	field->body_len = body_len;
	field->fill_char = ' ';
}

int	pf_write_field(t_spec *spec, t_field *field)
{
	int	left_aligned;
	int	padding;
	int	total;

	left_aligned = spec->minus;
	padding = spec->width - (field->prefix_len + field->zero_count
			+ field->body_len);
	total = 0;
	if (!left_aligned && field->fill_char == ' ')
		pf_accumulate(&total, pf_write_repeat(' ', padding));
	pf_accumulate(&total, pf_write(field->prefix, field->prefix_len));
	if (!left_aligned && field->fill_char == '0')
		pf_accumulate(&total, pf_write_repeat('0', padding));
	pf_accumulate(&total, pf_write_repeat('0', field->zero_count));
	pf_accumulate(&total, pf_write(field->body, field->body_len));
	if (left_aligned)
		pf_accumulate(&total, pf_write_repeat(' ', padding));
	return (total);
}

int	pf_write_number(t_spec *spec, const char *prefix, char *digits,
		int digit_count)
{
	t_field	field;
	int		zero_padded;

	if (spec->precision == 0 && digit_count == 1 && digits[0] == '0')
		digit_count = 0;
	pf_field_init(&field, digits, digit_count);
	field.prefix = prefix;
	field.prefix_len = (int)pf_strlen(prefix);
	if (spec->precision > digit_count)
		field.zero_count = spec->precision - digit_count;
	zero_padded = spec->zero && !spec->minus && spec->precision < 0;
	if (zero_padded)
		field.fill_char = '0';
	return (pf_write_field(spec, &field));
}
