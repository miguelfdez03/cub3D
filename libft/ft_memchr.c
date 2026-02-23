/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 12:52:10 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/11 13:49:37 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	unsigned char	*ptr;
	size_t			i;
	unsigned char	c2;

	ptr = (unsigned char *)s;
	c2 = (unsigned char)c;
	i = 0;
	while (i < n)
	{
		if (ptr[i] == c2)
			return ((void *)&ptr[i]);
		i++;
	}
	return (NULL);
}

// int main(void)
// {
// 	char ptr[] = "hola, como estas";

// 	char *y = ft_memchr(ptr, 'm', 30);
// 	printf("%s\n", y);
// 	return (0);
// }