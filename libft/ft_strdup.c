/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/12 19:17:22 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/13 00:31:19 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s1)
{
	char	*dup;

	dup = (char *)malloc(ft_strlen(s1) + 1);
	if (!dup)
		return (NULL);
	ft_memcpy(dup, s1, ft_strlen(s1) + 1);
	return (dup);
}

/* int main(void)
{
    const char *original = "Hola, mundo!";
    char *duplicado = ft_strdup(original);

    if (duplicado)
    {
        printf("Duplicado: %s\n", duplicado);
        free(duplicado);
    }
    else
        printf("Error al duplicar la cadena.\n");
    return (0);
} */