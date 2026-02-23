/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_string.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 13:10:42 by jose-daf          #+#    #+#             */
/*   Updated: 2025/07/15 18:16:06 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <libft.h>

int	print_string(char *str)
{
	int	size;

	size = 0;
	if (str == 0)
		return (print_string("(null)"));
	while (str[size])
		size += print_character(str[size]);
	return (size);
}

int	print_unsigned(unsigned int n)
{
	int	size;

	size = 0;
	if (n == 0)
		size += print_character('0');
	else
	{
		if (n / 10 != 0)
			print_unsigned(n / 10);
		print_character((n % 10) + '0');
		while (n > 0)
		{
			n /= 10;
			size++;
		}
	}
	return (size);
}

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
