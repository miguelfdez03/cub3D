/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_number.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 11:20:34 by jose-daf          #+#    #+#             */
/*   Updated: 2025/01/09 12:55:45 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	print_number(int n)
{
	int	size;

	size = 0;
	if (n == 0)
		size += print_character('0');
	if (n == -2147483648)
	{
		size += print_string("-2147483648");
		return (size);
	}
	if (n < 0)
	{
		size += print_character('-');
		n = -n;
	}
	if (n > 0)
		size += print_unsigned((unsigned int)n);
	return (size);
}
