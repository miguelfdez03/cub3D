/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validations_borders.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 20:20:00 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:22:09 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	check_first_last_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != '1' && line[i] != ' ')
			return (0);
		i++;
	}
	return (1);
}

static int	check_side_walls(char *line)
{
	int	i;
	int	end;

	i = 0;
	while (line[i] == ' ')
		i++;
	if (!line[i])
		return (1);
	end = ft_strlen(line) - 1;
	while (end >= 0 && line[end] == ' ')
		end--;
	if (end < 0)
		return (1);
	if (line[i] != '1' || line[end] != '1')
		return (0);
	return (1);
}

int	validate_map_borders(t_cub *cub)
{
	int	i;

	if (cub->map_height < 3)
		return (ft_printf("Error\nMap must have at least 3 rows\n"), 0);
	if (!check_first_last_line(cub->map[0]))
		return (ft_printf("Error\nTop border must contain walls\n"), 0);
	if (!check_first_last_line(cub->map[cub->map_height - 1]))
		return (ft_printf("Error\nBottom border must contain walls\n"), 0);
	i = 0;
	while (++i < cub->map_height - 1)
		if (!check_side_walls(cub->map[i]))
			return (ft_printf("Error\nMap side border is open at row %d\n",
					i), 0);
	return (1);
}
