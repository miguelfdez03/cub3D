/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 23:52:51 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/18 00:27:51 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*new_list;
	t_list	*new_obj;

	if (!lst || !f || !del)
		return (NULL);
	new_list = NULL;
	while (lst)
	{
		new_obj = ft_lstnew(f(lst -> content));
		if (!new_obj)
		{
			ft_lstclear(&new_list, del);
			return (NULL);
		}
		ft_lstadd_back(&new_list, new_obj);
		lst = lst -> next;
	}
	return (new_list);
}

/* void	*increment(void *content)
{
	int	*new_content = malloc(sizeof(int));
	if (!new_content)
		return (NULL);
	*new_content = *(int *)content + 1;
	return (new_content);
}
 */
/*void	delete_content(void *content)
{
	free(content);
}*/

/* int main(void)
{
    t_list *list = ft_lstnew(malloc(sizeof(int)));
    *(int *)list->content = 1;
    ft_lstadd_back(&list, ft_lstnew(malloc(sizeof(int))));
    *(int *)(list->next->content) = 2;
    ft_lstadd_back(&list, ft_lstnew(malloc(sizeof(int))));
    *(int *)(list->next->next->content) = 3;

    t_list *new_list = ft_lstmap(list, increment, delete_content);
    t_list *temp = list;
    printf("Lista original:\n");
    while (temp) {
        printf("%d ", *(int *)temp->content);
        temp = temp->next;
    }
    printf("\n");
    temp = new_list;
    printf("Nueva lista:\n");
    while (temp) {
        printf("%d ", *(int *)temp->content);
        temp = temp->next;
    }
    printf("\n");
    ft_lstclear(&list, delete_content);
    ft_lstclear(&new_list, delete_content);
	return 0;
} */
