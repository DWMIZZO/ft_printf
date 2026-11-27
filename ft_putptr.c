/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atouirta <atouirta@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 11:50:33 by username          #+#    #+#             */
/*   Updated: 2026/11/26 17:46:32 by atouirta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	put_base(unsigned long c, const char *base)
{
	size_t	i;
	int		y;
	char	str[16];
	int		n_base;

	i = 0;
	y = 0;
	n_base = ft_strlen(base);
	while (c)
	{
		str[i] = base[c % n_base];
		c /= n_base;
		i++;
	}
	y += i;
	while (i)
	{
		if (write(1, &str[--i], 1) == -1)
			return (-1);
	}
	return (y);
}

int	ft_putptr(void *p)
{
	int				count;
	unsigned long	v;

	count = 0;
	if (!p)
		return (ft_putstr("(nil)"));
	else
	{
		v = (unsigned long) p;
		if (ft_putstr("0x") == -1)
			return (-1);
		count = put_base(v, "0123456789abcdef");
		if (count == -1)
			return (-1);
	}
	return (count + 2);
}
