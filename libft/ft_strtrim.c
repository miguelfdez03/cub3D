/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtim.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/13 14:16:17 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/13 14:16:17 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*new_str(const char *s1, size_t start, size_t len)
{
	char	*str;
	size_t	i;

	if (len <= 0 || start >= ft_strlen(s1))
		return (ft_strdup(""));
	str = ft_calloc(len + 1, sizeof(char));
	if (!str)
		return (NULL);
	i = 0;
	while (i < len)
	{
		str[i] = s1[start + i];
		i++;
	}
	return (str);
}

static int	to_trim(const char *set, char c)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (c == set[i])
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strtrim(const char *s1, const char *set)
{
	int	i;
	int	j;

	i = 0;
	j = ft_strlen(s1) - 1;
	if (ft_strlen(s1) == 0)
		return (ft_strdup(""));
	while (to_trim(set, s1[i]))
		i++;
	while (to_trim(set, s1[j]) && j > i)
		j--;
	return (new_str(s1, i, j - i + 1));
}

// int main(void)
// {
//     const char *str = "bababaHello, World!bababa";
//     const char *set = "ba";
//     char *trimmed_str;

//     trimmed_str = ft_strtrim(str, set);
//     if (trimmed_str)
// 	{
//         printf("Original string: '%s'\n", str);
//         printf("Trimmed string: '%s'\n", trimmed_str);
//         free(trimmed_str);
//     }
// 	else
//         printf("Error trimming the string.\n");
//     return 0;
// }
