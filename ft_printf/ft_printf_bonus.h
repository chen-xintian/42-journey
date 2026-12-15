/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:50:09 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:26 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <stdarg.h>
# include <unistd.h>

# define PF_DECIMAL "0123456789"
# define PF_HEX_LOWER "0123456789abcdef"
# define PF_HEX_UPPER "0123456789ABCDEF"
# define PF_BUFFER_SIZE 24
# define PF_CHUNK_SIZE 32
# define PF_UNKNOWN -2

typedef struct s_spec
{
	int	minus;
	int	zero;
	int	plus;
	int	space;
	int	hash;
	int	width;
	int	precision;
}	t_spec;

typedef struct s_field
{
	const char	*prefix;
	int			prefix_len;
	int			zero_count;
	const char	*body;
	int			body_len;
	char		fill_char;
}	t_field;

typedef int	(*t_handler)(va_list *args, t_spec *spec);

typedef struct s_conv
{
	char		specifier;
	t_handler	handler;
}	t_conv;

typedef int	(*t_flag_handler)(t_spec *spec);

typedef struct s_flag
{
	char			symbol;
	t_flag_handler	handler;
}	t_flag;

int			ft_printf(const char *format, ...);

size_t		pf_strlen(const char *string);
int			pf_write(const char *string, size_t length);
char		*pf_utoa(unsigned long number, const char *base, char *end);
void		pf_accumulate(int *total, int written);
int			dispatch(char specifier, va_list *args, t_spec *spec);

int			pf_is_digit(char character);
int			pf_is_length_modifier(char character);
int			dispatch_flag(char symbol, t_spec *spec);
void		pf_parse_spec(const char *format, int *index, t_spec *spec);

int			pf_write_repeat(char character, int count);
void		pf_field_init(t_field *field, const char *body, int body_len);
int			pf_write_field(t_spec *spec, t_field *field);
int			pf_write_number(t_spec *spec, const char *prefix, char *digits,
				int digit_count);

int			handle_minus(t_spec *spec);
int			handle_zero(t_spec *spec);
int			handle_plus(t_spec *spec);
int			handle_space(t_spec *spec);
int			handle_hash(t_spec *spec);

int			handle_char(va_list *args, t_spec *spec);
int			handle_str(va_list *args, t_spec *spec);
int			handle_percent(va_list *args, t_spec *spec);
int			handle_ptr(va_list *args, t_spec *spec);
int			handle_int(va_list *args, t_spec *spec);
int			handle_uint(va_list *args, t_spec *spec);
int			handle_hex_lower(va_list *args, t_spec *spec);
int			handle_hex_upper(va_list *args, t_spec *spec);

#endif
