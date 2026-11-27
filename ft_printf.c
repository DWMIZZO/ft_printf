/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atouirta <atouirta@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 17:34:31 by username          #+#    #+#             */
/*   Updated: 2026/11/27 12:12:13 by atouirta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print(const char fmt, va_list args)
{
	if (fmt == 'd' || fmt == 'i')
		return (ft_putnbr_base(va_arg(args, int), "0123456789"));
	if (fmt == 's')
		return (ft_putstr(va_arg(args, char *)));
	if (fmt == 'c')
		return (ft_putchr(va_arg(args, int)));
	if (fmt == 'x')
		return (ft_putnbr_base(va_arg(args, unsigned int),
				"0123456789abcdef"));
	if (fmt == 'X')
		return (ft_putnbr_base(va_arg(args, unsigned int),
				"0123456789ABCDEF"));
	if (fmt == 'u')
		return (ft_putnbr_base(va_arg(args, unsigned int), "0123456789"));
	if (fmt == 'p')
		return (ft_putptr(va_arg(args, void *)));
	if (fmt == '%')
		return (ft_putchr('%'));
	return (0);
}

static int	print_check(const char *fmt, va_list args)
{
	int	i;
	int	count;
	int	count_error;

	i = 0;
	count = 0;
	while (fmt && fmt[i])
	{
		count_error = 0;
		if (fmt[i] == '%' && fmt[i + 1])
			count_error = print(fmt[++i], args);
		else if (fmt[i] != '%')
			count_error = ft_putchr(fmt[i]);
		if (count_error == -1)
			return (-1);
		count += count_error;
		i++;
	}
	return (count);
}

int	ft_printf(const char *fmt, ...)
{
	va_list	args;
	int		count;

	va_start(args, fmt);
	count = print_check(fmt, args);
	va_end(args);
	return (count);
}
