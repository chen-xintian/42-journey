/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_flags_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chenx <chenx@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:50:45 by chenx             #+#    #+#             */
/*   Updated: 2026/12/15 14:28:42 by chenx            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	handle_minus(t_spec *spec)
{
	spec->minus = 1;
	return (1);
}

int	handle_zero(t_spec *spec)
{
	spec->zero = 1;
	return (1);
}

int	handle_plus(t_spec *spec)
{
	spec->plus = 1;
	return (1);
}

int	handle_space(t_spec *spec)
{
	spec->space = 1;
	return (1);
}

int	handle_hash(t_spec *spec)
{
	spec->hash = 1;
	return (1);
}
