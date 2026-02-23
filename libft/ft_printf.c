/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 11:35:55 by jose-daf          #+#    #+#             */
/*   Updated: 2025/01/14 11:33:03 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	check_character(va_list argument, const char word)
{
	int	size;

	size = 0;
	if (word == 'c')
		size += print_character(va_arg(argument, int));
	else if (word == 's')
		size += print_string(va_arg(argument, char *));
	else if (word == 'd' || word == 'i')
		size += print_number(va_arg(argument, int));
	else if (word == 'u')
		size += print_unsigned(va_arg(argument, unsigned int));
	else if (word == 'p')
		size += print_pointer(va_arg(argument, long));
	else if (word == 'x' || word == 'X')
		size += print_hexadecimal(va_arg(argument, unsigned int), word);
	else if (word == '%')
		size += print_character('%');
	return (size);
}

int	ft_printf(const char *str, ...)
{
	int		i;
	int		size;
	va_list	argument;

	i = 0;
	size = 0;
	va_start(argument, str);
	while (str[i])
	{
		if (str[i] == '%')
		{
			size += check_character(argument, str[i + 1]);
			i++;
		}
		else
			size += print_character(str[i]);
		i++;
	}
	va_end(argument);
	return (size);
}

// int main(void)
// {
// 	char	word = 'F';

// 	ft_printf("the character is %c\n", word);
// 	return (0);

// 	char	string[] = "hellow world";

// 	ft_printf("%s\n", string);
// 	return (0);*/

// 	int	number = -33;

// 	ft_printf("%d\n", number);
// 	return (0) */

// 	unsigned int	a = 33;
// 	int	size;

// 	ft_printf("%u\n", a);
// 	return (0);

// 	unsigned int	number = 15;
// 	char	format = 'x';
// 	int	length = print_hexadecimal(number, format);

// 	ft_printf("\n%d\n", length);
// 	return (1);
// }