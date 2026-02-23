/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_pointer.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 11:40:08 by jose-daf          #+#    #+#             */
/*   Updated: 2025/01/14 10:14:06 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	length_pointer(unsigned long long ptr)
{
	int	len;

	len = 0;
	while (ptr > 0)
	{
		len++;
		ptr /= 16;
	}
	return (len);
}

static void	search_pointer(unsigned long long ptr)
{
	if (ptr >= 16)
	{
		search_pointer(ptr / 16);
		search_pointer(ptr % 16);
	}
	else
	{
		if (ptr < 10)
			print_character(ptr + '0');
		else
			print_character(ptr - 10 + 'a');
	}
}

int	print_pointer(unsigned long long ptr)
{
	int	size;

	size = 0;
	if (ptr == 0)
		return (print_string("(nil)"));
	else
		size += print_string("0x");
	{
		search_pointer(ptr);
		size += length_pointer(ptr);
	}
	return (size);
}

/* int main(void)
{
	ft_printf(" %p %d", 0, 0);
	printf(" %p %d", 0, 0);
	
} */
