/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 13:46:35 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/16 16:06:17 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(const char *s, char (*f)(unsigned int, char))
{
	char	*result;
	int		i;

	result = (char *)malloc((ft_strlen(s) * sizeof(char) + 1));
	if (!result)
		return (NULL);
	i = 0;
	while (s[i] != '\0')
	{
		result[i] = f(i, s[i]);
		i++;
	}
	result[i] = '\0';
	return (result);
}
/* char to_uppercase(unsigned int i, char c)
{
    if (c >= 'a' && c <= 'z')
        c = c - 32;
    return c;
}

int main(void)
{
	const char *s = "hola, como estas?";
	char *result = ft_strmapi(s, to_uppercase);

	if (result)
	{
		printf("%s\n", result);
		free(result);
	}
	return (0);
} */