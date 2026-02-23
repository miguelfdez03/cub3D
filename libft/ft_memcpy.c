/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:21:43 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/13 00:19:37 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	char		*dest2;
	const char	*src2;
	size_t		p;

	if (dest == NULL && src == NULL)
		return (NULL);
	dest2 = (char *)dest;
	src2 = (const char *)src;
	p = 0;
	while (p < n)
	{
		dest2[p] = src2[p];
		p++;
	}
	return (dest);
}

// int main(void)
// {
// 	char src[] = "hola que tal";
// 	char *dest; 

// 	ft_memcpy(dest, src, ft_strlen(src) + 1);
// 	printf("original:%s\n", src);
// 	printf("copia:%s\n", dest);
// 	return (0);
// }