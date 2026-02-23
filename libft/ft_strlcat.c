/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 13:04:09 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/16 12:26:55 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dest, const char *src, size_t n)
{
	size_t	dest_len;
	size_t	src_len;
	int		i;

	dest_len = ft_strlen(dest);
	src_len = ft_strlen(src);
	i = 0;
	if (dest_len > n)
		return (src_len + n);
	if (dest_len >= n)
		return (n + src_len);
	while (src[i] && (dest_len + i) < (n - 1))
	{
		dest[dest_len + i] = src[i];
		i++;
	}
	dest[dest_len + i] = '\0';
	return (dest_len + src_len);
}

	// size_t strlcat(char *dst, const char *src, size_t n) {
	//     char *p = dst;
	//     while (n != 0 && *p != '\0') {
	//         p++;
	//         n--;
	//     }
	//     if (n != 0) {
	//         for (; --n != 0; p++, src++) {
	//             if ((*p = *src) == '\0')
	//                 return p - dst;
	//         }
	//         *p = '\0';
	//     }
	//     return (p - dst) + strlen(src);
	// }

	// int	main(void)
	// {
	// 	char dest[15] = "rrrrrrrrrrrrrrr";

	// 	int fi = ft_strlcat(dest, "keloke", 10);
	// 	int f = strlcat(dest, "keloke", 10);
	// 	printf("%s\n %i\n", dest, fi);
	// 	printf("%s\n %i\n", dest, f);
	// 	return (0);
	// }