/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 21:00:05 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/17 22:09:30 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstlast(t_list *lst)
{
	t_list	*tmp;

	if (!lst)
		return (NULL);
	tmp = lst;
	while (tmp -> next)
		tmp = tmp -> next;
	return (tmp);
}

/* int main(void)
{
	t_list *head = ft_lstnew("Node 1");
	head->next = ft_lstnew("Node 2");
	head->next->next = ft_lstnew("Node 3");

	t_list *last = ft_lstlast(head);
	if (last)
		printf("Last node content: %s\n", (char *)last->content);
	else
		printf("The list is empty.\n");
	t_list *tmp;
	while (head)
	{
		tmp = head;
		head = head -> next;
		free(tmp);
	}
	return 0;
} */
