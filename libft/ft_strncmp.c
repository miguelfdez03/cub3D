/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 11:51:01 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/11 12:40:44 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	o;

	o = 0;
	while ((s1[o] || s2[o]) && n > o)
	{
		if (s1[o] != s2[o])
			return ((unsigned char)s1[o] - (unsigned char)s2[o]);
		o++;
	}
	return (0);
}

// int main(void)
// {
// 	char s1[] = "hola, buenas";
// 	char s2[] = "holaa, buenas";
// 	size_t n = 99;

// 	char f = ft_strncmp(s1, s2, n);

// 	printf("%d\n", f);
// 	return (0);
// }