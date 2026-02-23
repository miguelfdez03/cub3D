/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 23:02:01 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/17 23:14:07 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	del(void *content)
{
	free(content);
}

void	ft_lstdelone(t_list *lst, void (*del)(void *))
{
	del(lst -> content);
	free(lst);
}

/* int	main(void)
{
	t_list *node = ft_lstnew(malloc(sizeof(int)));
	if (node && node->content)
	{
		*(int *)(node -> content) = 42;
		printf("Contenido antes de eliminar: %d\n", *(int *)(node->content));
		ft_lstdelone(node, del);
		printf("Nodo eliminado.\n");
	}
	else
		printf("Error al crear el nodo.\n");
	return (0);
} */
