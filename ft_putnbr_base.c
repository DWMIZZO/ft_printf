/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_base.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atouirta <atouirta@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 10:13:37 by username          #+#    #+#             */
/*   Updated: 2026/11/26 17:34:29 by atouirta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static long	check(long *c)
{
	if (*c == 0)
	{
		if (write(1, "0", 1) == -1)
			return (-1);
	}
	if (*c < 0)
	{
		if (write(1, "-", 1) == -1)
			return (-1);
		*c = -*c;
		return (*c);
	}
	return (0);
}

int	ft_putnbr_base(long c, const char *base)
{
	size_t	i;
	int		y;
	char	str[11];
	int		n_base;

	i = 0;
	y = 0;
	if (c <= 0)
	{
		if (check(&c) == -1)
			return (-1);
		y = 1;
	}
	n_base = ft_strlen(base);
	while (c)
	{
		str[i] = base[c % n_base];
		c /= n_base;
		i++;
	}
	y += i;
	while (i)
		if (write(1, &str[--i], 1) == -1)
			return (-1);
	return (y);
}
