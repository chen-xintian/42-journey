/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:50:21 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:33 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

# define FTPF_DECIMAL "0123456789"
# define FTPF_HEX_LOWER "0123456789abcdef"
# define FTPF_HEX_UPPER "0123456789ABCDEF"
# define FTPF_BUFFER_SIZE 24
# define FTPF_UNKNOWN -2

typedef int	(*t_handler)(va_list *args);

typedef struct s_conv
{
	char		specifier;
	t_handler	handler;
}	t_conv;

int			ft_printf(const char *format, ...);

size_t		ftpf_strlen(const char *string);
int			ftpf_write(const char *string, size_t length);
char		*ftpf_utoa(unsigned long number, const char *base, char *end);
int			ftpf_dispatch(char specifier, va_list *args);

int			ftpf_handle_char(va_list *args);
int			ftpf_handle_str(va_list *args);
int			ftpf_handle_percent(va_list *args);
int			ftpf_handle_ptr(va_list *args);
int			ftpf_handle_int(va_list *args);
int			ftpf_handle_uint(va_list *args);
int			ftpf_handle_hex_lower(va_list *args);
int			ftpf_handle_hex_upper(va_list *args);

#endif
