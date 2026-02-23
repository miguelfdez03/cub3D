/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putchar_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/13 18:54:11 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/13 18:54:11 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

// #include <fcntl.h>
// int main(void)
// {
// 	int fd = open("file.txt", O_RDWR | O_APPEND);
// 	ft_putchar_fd('b', fd);
// 	close(fd);
// 	return (0);
// }