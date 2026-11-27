/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atouirta <atouirta@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 17:37:07 by username          #+#    #+#             */
/*   Updated: 2026/11/27 12:10:23 by atouirta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

// LIBRARIES :
# include <unistd.h>
# include <stdarg.h>

// MANDATORY FUNCTIONS :
int		ft_printf(const char *fmt, ...);
size_t	ft_strlen(const char *s);
int		ft_putstr(char *s);
int		ft_putchr(int c);
int		ft_putnbr_base(long c, const char *base);
int		ft_putptr(void *p);

#endif
