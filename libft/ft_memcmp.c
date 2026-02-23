/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 13:53:18 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/11 15:15:55 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	int				o;
	unsigned char	*str1;
	unsigned char	*str2;

	str1 = (unsigned char *)s1;
	str2 = (unsigned char *)s2;
	o = 0;
	while (n > 0)
	{
		if (str1[o] != str2[o])
			return ((unsigned int)str1[o] - (unsigned int)str2[o]);
		o++;
		n--;
	}
	return (0);
}

/* int main(void)
{
	char s1[] = "hola, como estas";
	char s2[] = "hola, como estas";
	size_t n = 100;

	char f = ft_memcmp(s1, s2, n);

	printf("%d\n", f);
	return (0);
} */