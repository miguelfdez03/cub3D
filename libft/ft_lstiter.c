/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 23:43:23 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/17 23:52:00 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	t_list	*tmp;

	tmp = lst;
	while (tmp)
	{
		f(tmp -> content);
		tmp = tmp -> next;
	}
}

/* t_list  *ft_lstnew(void *content);
void    ft_lstadd_back(t_list **lst, t_list *new);
void    ft_lstiter(t_list *lst, void (*f)(void *));

void print_content(void *content)
{
    printf("Contenido: %d\n", *(int *)content);
}

int main(void)
{
    t_list *list = NULL;

    int *val1 = malloc(sizeof(int));
    int *val2 = malloc(sizeof(int));
    int *val3 = malloc(sizeof(int));
    
    if (val1) *val1 = 1;
    if (val2) *val2 = 2;
    if (val3) *val3 = 3;

    ft_lstadd_back(&list, ft_lstnew(val1));
    ft_lstadd_back(&list, ft_lstnew(val2));
    ft_lstadd_back(&list, ft_lstnew(val3));

    ft_lstiter(list, print_content);
    ft_lstclear(&list, free);
    return 0;
} */
