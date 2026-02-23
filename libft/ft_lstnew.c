/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 17:40:37 by jose-daf          #+#    #+#             */
/*   Updated: 2024/12/17 19:24:31 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*element;

	element = malloc(sizeof(t_list));
	if (!element)
		return (NULL);
	element -> content = content;
	element -> next = NULL;
	return (element);
}

/* int main(void)
{
    t_list *new_element;
    char *content = "Hello, world!";

    new_element = ft_lstnew(content);
    if (new_element == NULL)
    {
        printf("Failed to create new list element.\n");
        return (1);
    }
    printf("Content: %s\n", (char *)new_element->content);
    printf("Next: %p\n", (void *)new_element->next);
    free(new_element);
    return (0);
} */
