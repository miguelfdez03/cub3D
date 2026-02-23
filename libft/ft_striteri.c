/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 00:40:50 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/17 00:40:50 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_striteri(char *s, void (*f)(unsigned int, char*))
{
	unsigned int	i;

	i = 0;
	while (s[i])
	{
		(*f)(i, &s[i]);
		i++;
	}
}

// void	capitalize(unsigned int i, char *c)
// {
// 	(void)i;
// 	if (*c >= 'a' && *c <= 'z')
// 		*c = *c - ('a' - 'A');
// }

// int main(void)
// {
//     char str[] = "hello world!";

//     printf("Original: %s\n", str);
//     ft_striteri(str, capitalize);
//     printf("Modified: %s\n", str);
//     return 0;
// }
