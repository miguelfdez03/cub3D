/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 17:24:40 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/13 12:20:25 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_atoi(const char *str)
{
	int	negative;
	int	result;

	while (((*str >= 9) && (*str <= 13)) || *str == ' ')
		str++;
	negative = 1;
	if (*str == '-')
	{
		negative = -1;
		str++;
	}
	else if (*str == '+')
		str++;
	result = 0;
	while (*str >= '0' && *str <= '9')
	{
		result = (result * 10) + (*str - '0');
		str++;
	}
	return (result * negative);
}

// int main(void)
// {
// 	char str1[] = "  asd12";

// 	printf("%d\n", ft_atoi(str1));
// 	return (0);
// }