/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 12:02:09 by jose-daf          #+#    #+#             */
/*   Updated: 2025/07/15 17:11:32 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc_bzero(size_t count, size_t size)
{
	unsigned char	*tmp;
	size_t			i;

	i = 0;
	tmp = malloc(count * size);
	if (!tmp)
		return (NULL);
	while (i < count * size)
	{
		tmp[i] = 0;
		i++;
	}
	return (tmp);
}

unsigned long int	ft_strlen(const char *str)
{
	size_t	length;

	length = 0;
	while (str[length] != '\0')
		length++;
	return (length);
}

char	*ft_strchr(const char *s, int c)
{
	unsigned int	count;
	char			*ptr;

	ptr = (char *)s;
	count = 0;
	while (ptr[count])
	{
		if (ptr[count] == (char)c)
			return (&ptr[count]);
		count ++;
	}
	if (ptr[count] == (char)c)
		return (&ptr[count]);
	return (NULL);
}

char	*ft_strjoin_gnl(char *s1, char *s2, int del)
{
	char	*res;
	int		i;
	int		j;

	i = 0;
	j = 0;
	res = (char *)malloc((ft_strlen(s1) + ft_strlen(s2) + 1) * sizeof(char));
	if (!res)
		return (NULL);
	while (s1[i])
		res[j++] = s1[i++];
	i = 0;
	while (s2[i])
		res[j++] = s2[i++];
	res[j] = 0;
	if (del == 1 || del == 3)
		free(s1);
	if (del == 2 || del == 3)
		free(s2);
	return (res);
}
