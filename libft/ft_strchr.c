/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 12:49:22 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/16 11:28:04 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	unsigned int	count;
	char			*ptr;

	ptr = (char *)s;
	count = 0;
	while (ptr[count])
	{
		if (ptr[count] == (char)c)
		{
			return (&ptr[count]);
		}
		count ++;
	}
	if (ptr[count] == (char)c)
		return (&ptr[count]);
	return (NULL);
}

// int main(void)
// {
// 	char r[] = "hola que tal";

// 	char *y = ft_strchr(r, 'q');
// 	printf("%s\n", y);
// 	return (0);
// }