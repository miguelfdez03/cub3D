/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/12 16:50:04 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/12 22:38:43 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>

void	*ft_calloc(size_t count, size_t size)
{
	unsigned char	*tmp;
	size_t			i;

	i = 0;
	tmp = malloc(count * size);
	if (!tmp)
		return (NULL);
	while (i < count * size)
	{
		tmp[i] = '\0';
		i++;
	}
	return (tmp);
}

/* int main()
{
    int *arr;
    size_t count = 100;
    size_t size = sizeof(int);

    arr = (int *)ft_calloc(count, size);
    if (arr == NULL)
        return 1;
    for (size_t i = 0; i < count; i++)
        printf("arr[%zu] = %d\n", i, arr[i]);
    free(arr);
    return 0;
} */
