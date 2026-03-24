/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_map_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 20:20:00 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:22:09 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	grow_map_buffer(t_cub *cub, int *capacity)
{
	char	**new_map;
	int		i;

	new_map = malloc(sizeof(char *) * ((*capacity * 2) + 1));
	if (!new_map)
		return (0);
	i = -1;
	while (++i < cub->map_height)
		new_map[i] = cub->map[i];
	new_map[i] = NULL;
	free(cub->map);
	cub->map = new_map;
	*capacity *= 2;
	return (1);
}

static int	append_map_line(t_cub *cub, char *line, int *capacity)
{
	if (*capacity == 0)
	{
		*capacity = 8;
		cub->map = malloc(sizeof(char *) * (*capacity + 1));
		if (!cub->map)
			return (0);
		cub->map[0] = NULL;
	}
	if (cub->map_height >= *capacity)
		if (!grow_map_buffer(cub, capacity))
			return (0);
	cub->map[cub->map_height++] = line;
	cub->map[cub->map_height] = NULL;
	if ((int)ft_strlen(line) > cub->map_width)
		cub->map_width = ft_strlen(line);
	return (1);
}

int	parser_is_map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (!ft_strchr("01NSEW ", line[i]))
			return (0);
		i++;
	}
	return (1);
}

int	parser_handle_map_line(t_cub *cub, char *line, int *map_capacity)
{
	if (!parser_is_map_line(line))
		return (ft_printf("Error\nInvalid map row "
				"(allowed chars: 0,1,N,S,E,W,space)\n"), 0);
	if (!append_map_line(cub, line, map_capacity))
		return (ft_printf("Error\nMemory allocation failed\n"), 0);
	return (1);
}
