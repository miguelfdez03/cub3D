/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_string.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 13:10:42 by jose-daf          #+#    #+#             */
/*   Updated: 2025/01/09 12:49:51 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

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
