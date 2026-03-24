/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_player.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 20:20:00 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:22:09 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	parser_drain_remaining_lines(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}

static void	set_player_direction(t_cub *cub, char dir)
{
	if (dir == 'N')
		cub->dir_x = -1.0;
	else if (dir == 'S')
		cub->dir_x = 1.0;
	else
		cub->dir_x = 0.0;
	if (dir == 'E')
		cub->dir_y = 1.0;
	else if (dir == 'W')
		cub->dir_y = -1.0;
	else
		cub->dir_y = 0.0;
	cub->plane_x = -cub->dir_y * 0.66;
	cub->plane_y = cub->dir_x * 0.66;
}

static int	mark_player(t_cub *cub, int i, int j, int *found)
{
	if (*found)
		return (ft_printf("Error\nMultiple player spawns found\n"), 0);
	cub->pos_x = i + 0.5;
	cub->pos_y = j + 0.5;
	set_player_direction(cub, cub->map[i][j]);
	cub->map[i][j] = '0';
	*found = 1;
	return (1);
}

int	parser_find_player(t_cub *cub)
{
	int	i;
	int	j;
	int	found;

	found = 0;
	i = -1;
	while (++i < cub->map_height)
	{
		j = -1;
		while (cub->map[i][++j])
		{
			if (ft_strchr("NSEW", cub->map[i][j]))
			{
				if (!mark_player(cub, i, j, &found))
					return (0);
			}
		}
	}
	if (!found)
		return (ft_printf("Error\nPlayer spawn missing\n"), 0);
	return (1);
}

void	parser_normalize_map_lines(t_cub *cub)
{
	int		i;
	int		len;
	char	*new_line;

	i = -1;
	while (++i < cub->map_height)
	{
		len = ft_strlen(cub->map[i]);
		if (len >= cub->map_width)
			continue ;
		new_line = ft_calloc(cub->map_width + 1, sizeof(char));
		if (!new_line)
			return ;
		ft_memcpy(new_line, cub->map[i], len);
		ft_memset(new_line + len, ' ', cub->map_width - len);
		free(cub->map[i]);
		cub->map[i] = new_line;
	}
}
