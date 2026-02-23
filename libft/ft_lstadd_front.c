/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 20:30:58 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/17 20:47:22 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_front(t_list **alst, t_list *new)
{
	new -> next = *alst;
	*alst = new;
}
// int main(void)
// {
//     t_list *head = NULL;
//     t_list *new_node;

//     new_node = ft_lstnew("New nodo");
//     if (!new_node)
//         return (1);
//     ft_lstadd_front(&head, new_node);
//     if (head)
//         printf("Content of the first node: %s\n", (char *)head->content);
//     free(new_node);
//     return (0);
// }
