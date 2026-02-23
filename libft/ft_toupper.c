/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_toupper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 20:47:51 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/10 12:22:07 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_toupper(int c)
{
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}

// int main(void)
// {
// 	int c;
// 	int i = 'A';
//     while (i <= 'Z')
//     {
//         c = ft_toupper(i);
//         write(1, &c, 1);
//         i++;
//     }

	// ft_toupper(n);
	// printf("%c\n", ft_toupper(n));
	// return (0);
// }