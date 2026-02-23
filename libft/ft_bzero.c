/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 14:08:31 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/17 18:00:09 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *str, size_t n)
{
	unsigned char	*str2;

	str2 = str;
	while (n--)
		*str2++ = 0;
}

// int main(void)
// {
// 	char	d[20] = "hola que tal";

// 	ft_bzero(d, 4);
// 	for (int i = 0; i < 20; i++) {
// 		printf("%d -> %c\n", i, d[i]);
// 	}
// 	return 0;
// }