/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 19:13:14 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:35:26 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	free_cub_data(t_cub *cub)
{
	int	i;

	if (cub->no_texture)
		free(cub->no_texture);
	if (cub->so_texture)
		free(cub->so_texture);
	if (cub->we_texture)
		free(cub->we_texture);
	if (cub->ea_texture)
		free(cub->ea_texture);
	if (cub->map)
	{
		i = -1;
		while (++i < cub->map_height)
			free(cub->map[i]);
		free(cub->map);
	}
	i = -1;
	while (++i < 4)
		if (cub->textures[i])
			mlx_delete_texture(cub->textures[i]);
}

static void	init_parser_data(t_cub *cub)
{
	cub->floor_color = -1;
	cub->ceiling_color = -1;
	cub->map_width = 0;
	cub->map_height = 0;
}

int	parse_cub_file(t_cub *cub, char *filename)
{
	int	fd;

	if (!parser_is_valid_cub_filename(filename))
		return (ft_printf("Error\nInvalid map filename "
				"(expected non-hidden '*.cub', e.g. a.cub)\n"), 0);
	init_parser_data(cub);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_printf("Error\nCannot open map file: %s\n", filename), 0);
	if (!parser_parse_file_content(cub, fd))
		return (parser_drain_remaining_lines(fd), close(fd), 0);
	close(fd);
	parser_normalize_map_lines(cub);
	if (!parser_find_player(cub))
		return (0);
	if (!validate_map(cub))
		return (0);
	return (1);
}
