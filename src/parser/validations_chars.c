/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validations_chars.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 20:20:00 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:22:09 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	is_valid_char(char c)
{
	return (ft_strchr("01NSEW ", c) != NULL);
}

int	validate_map_chars(t_cub *cub)
{
	int	i;
	int	j;

	i = -1;
	while (++i < cub->map_height)
	{
		if (!cub->map[i])
			return (ft_printf("Error\nInternal parser error\n"), 0);
		j = -1;
		while (cub->map[i][++j])
			if (!is_valid_char(cub->map[i][j]))
				return (ft_printf("Error\nInvalid map character\n"), 0);
	}
	return (1);
}
