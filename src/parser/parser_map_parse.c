/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_map_parse.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 20:20:00 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:24:35 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	process_pre_map_line(t_cub *cub, char *line, int *map_started)
{
	int	status;

	if (parser_is_blank_line(line))
		return (2);
	status = parser_parse_config_line(cub, line);
	if (status == -1)
		return (0);
	if (status == 1)
		return (2);
	if (!parser_is_config_complete(cub) && parser_is_map_line(line))
		return (ft_printf("Error\nMap found before full configuration\n"), 0);
	if (!parser_is_config_complete(cub))
		return (ft_printf("Error\nUnknown configuration line before map\n"), 0);
	if (!parser_is_map_line(line))
		return (ft_printf("Error\nNon-map content found after config\n"), 0);
	*map_started = 1;
	return (1);
}

static int	check_parsed_content(t_cub *cub)
{
	if (!parser_is_config_complete(cub))
		return (ft_printf("Error\nMissing required configuration keys\n"), 0);
	if (!cub->map || cub->map_height == 0)
		return (ft_printf("Error\nMap block is missing\n"), 0);
	return (1);
}

static int	parse_current_line(t_cub *cub, char *line,
			int *map_started, int *map_capacity)
{
	int	step;

	step = 1;
	parser_strip_trailing_newline(line);
	if (!*map_started)
		step = process_pre_map_line(cub, line, map_started);
	if (step == 0)
		return (0);
	if (step == 2)
		return (2);
	if (!parser_handle_map_line(cub, line, map_capacity))
		return (0);
	return (1);
}

int	parser_parse_file_content(t_cub *cub, int fd)
{
	char	*line;
	int		map_started;
	int		state;
	int		map_capacity;

	map_started = 0;
	map_capacity = 0;
	line = get_next_line(fd);
	while (line)
	{
		state = parse_current_line(cub, line, &map_started, &map_capacity);
		if (state == 0)
			return (free(line), 0);
		if (state == 2)
			free(line);
		line = get_next_line(fd);
	}
	return (check_parsed_content(cub));
}
