/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 12:09:42 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/10 11:55:35 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	char		*dest2;
	const char	*src2;
	int			l;

	dest2 = (char *)dest;
	src2 = (const char *)src;
	l = n;
	if (n == 0)
		return (dest);
	if (dest2 > src2)
	{
		while (l > 0)
		{
			l--;
			dest2[l] = src2[l];
		}
	}
	else
	{
		ft_memcpy(dest2, src2, n);
	}
	return (dest);
}

// int	main(void)
// {
// 	char src[] = "hola, que tal";
// 	char dest[50] = "mundo";

// 	ft_memmove(dest, src, ft_strlen(src) + 1);
// 	printf("sin solapar %s\n", dest);
// 	ft_memmove(src + 3, src, ft_strlen(src) + 1);
// 	printf("solapado %s\n", dest);
// 	return (0);
// }