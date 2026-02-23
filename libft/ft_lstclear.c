/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 23:18:58 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/17 23:42:19 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*tmp;

	while (*lst)
	{
		tmp = (*lst)-> next;
		ft_lstdelone(*lst, del);
		*lst = tmp;
	}
}

// void	del(void *content);

/* int main(void)
{
	t_list	*list = NULL;
	ft_lstadd_back(&list, ft_lstnew(malloc(sizeof(int))));
	ft_lstadd_back(&list, ft_lstnew(malloc(sizeof(int))));
	ft_lstadd_back(&list, ft_lstnew(malloc(sizeof(int))));

	if (list && list->content)
		*(int *)(list->content) = 1;
	if (list->next && list->next->content)
		*(int *)(list->next->content) = 2;
	if (list->next->next && list->next->next->content)
		*(int *)(list->next->next->content) = 3;
	t_list *tmp = list;
	while (tmp)
	{
		printf("Contenido: %d\n", *(int *)(tmp->content));
		tmp = tmp->next;
	}
	ft_lstclear(&list, del);
	printf("Lista después de ft_lstclear: %p\n", (void *)list);

	return 0;
} */
