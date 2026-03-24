/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validations_closed.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 20:20:00 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:23:07 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	flood_fill(char **map, int x, int y, int h)
{
	if (x < 0 || x >= h || !map[x])
		return (0);
	if (y < 0 || y >= (int)ft_strlen(map[x]))
		return (0);
	if (map[x][y] == '1' || map[x][y] == 'X')
		return (1);
	if (map[x][y] == ' ')
		return (0);
	map[x][y] = 'X';
	if (!flood_fill(map, x + 1, y, h))
		return (0);
	if (!flood_fill(map, x - 1, y, h))
		return (0);
	if (!flood_fill(map, x, y + 1, h))
		return (0);
	if (!flood_fill(map, x, y - 1, h))
		return (0);
	return (1);
}

static void	free_partial_copy(char **copy, int count)
{
	int	i;

	i = -1;
	while (++i < count)
		free(copy[i]);
	free(copy);
}

static char	**copy_map(t_cub *cub)
{
	char	**copy;
	int		i;

	copy = malloc(sizeof(char *) * (cub->map_height + 1));
	if (!copy)
		return (NULL);
	i = -1;
	while (++i < cub->map_height)
	{
		copy[i] = ft_strdup(cub->map[i]);
		if (!copy[i])
			return (free_partial_copy(copy, i), NULL);
	}
	copy[i] = NULL;
	return (copy);
}

static void	free_map_copy(char **copy, int h)
{
	int	i;

	i = -1;
	while (++i < h)
		free(copy[i]);
	free(copy);
}

int	validate_map_closed(t_cub *cub)
{
	char	**copy;
	int		i;
	int		j;

	copy = copy_map(cub);
	if (!copy)
		return (ft_printf("Error\nMemory allocation failed\n"), 0);
	i = -1;
	while (++i < cub->map_height)
	{
		j = -1;
		while (copy[i][++j])
			if (ft_strchr("0NSEW", copy[i][j])
				&& !flood_fill(copy, i, j, cub->map_height))
				return (free_map_copy(copy, cub->map_height),
					ft_printf("Error\nMap is open near [%d][%d]\n", i, j), 0);
	}
	free_map_copy(copy, cub->map_height);
	return (1);
}
