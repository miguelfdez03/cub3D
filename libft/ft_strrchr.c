/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 15:02:42 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/11 11:45:45 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int				count;
	char			*ptr;

	ptr = (char *)s;
	count = ft_strlen(s) - 1;
	if (s[count + 1] == '\0' && c == '\0')
		return ((char *)&s[count + 1]);
	while (count >= 0)
	{
		if (ptr[count] == (char)c)
		{
			return (&ptr[count]);
		}
		count --;
	}
	if (ptr[count] == (char)c)
		return (&ptr[ft_strlen(ptr)]);
	return (NULL);
}

// int main(void)
// {
// 	char r[] = "abcdef";

// 	char *y = ft_strrchr(r, 1024);
// 	char *yi = strrchr(r, 1024);
// 	printf("%p\n", y);
// 	printf("%p\n", yi);
// 	return (0);
// }