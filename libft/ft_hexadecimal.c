/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hexadecimal.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 16:52:43 by jose-daf          #+#    #+#             */
/*   Updated: 2025/01/14 11:24:56 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	search_hexadecimal(unsigned int num, const char word)
{
	if (num >= 16)
	{
		search_hexadecimal(num / 16, word);
		search_hexadecimal(num % 16, word);
	}
	else
	{
		if (num < 10)
			print_character(num + '0');
		else
		{
			if (word == 'x')
				print_character(num - 10 + 'a');
			if (word == 'X')
				print_character(num - 10 + 'A');
		}
	}
}

static int	length_hexadecimal(unsigned int num)
{
	int	len;

	len = 0;
	while (num != 0)
	{
		len++;
		num = num / 16;
	}
	return (len);
}

int	print_hexadecimal(unsigned int num, const char word)
{
	if (num == 0)
		return (print_character('0'));
	else
		search_hexadecimal(num, word);
	return (length_hexadecimal(num));
}
