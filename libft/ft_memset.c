/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 11:08:49 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/05 19:14:37 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *str, int c, size_t n)
{
	char			*str2;
	unsigned long	x;

	str2 = (char *)str;
	x = 0;
	while (x < n)
	{
		str2[x] = c;
		x++;
	}
	return (str);
}

// int main(void)
// {
// 	char str[50] = "diselo hermano";

// 	printf("original:%s\n", str);
// 	ft_memset(str, 'f', 4);
// 	printf("%s\n", str);
// 	return 0;
// }