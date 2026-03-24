/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_config.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 20:20:00 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:22:09 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	line_starts_with(char *line, const char *id)
{
	int	id_len;

	id_len = ft_strlen((char *)id);
	if (ft_strncmp(line, id, id_len) != 0)
		return (0);
	return (parser_is_space_char(line[id_len]));
}

static int	parse_texture_line(char **slot, char *trimmed, const char *id)
{
	char	*value;
	int		id_len;
	int		idx;

	if (!line_starts_with(trimmed, id))
		return (0);
	if (*slot)
		return (ft_printf("Error\nDuplicate config identifier: %s\n", id), -1);
	id_len = ft_strlen((char *)id);
	idx = id_len;
	while (trimmed[idx] && parser_is_space_char(trimmed[idx]))
		idx++;
	if (!trimmed[idx])
		return (ft_printf("Error\nMissing texture path for %s\n", id), -1);
	value = ft_strtrim(trimmed + idx, " \t\r\n");
	if (!value)
		return (ft_printf("Error\nMemory allocation failed\n"), -1);
	if (!*value || ft_strchr(value, ' ') || ft_strchr(value, '\t'))
		return (free(value), ft_printf("Error\nInvalid texture path "
				"for %s\n", id), -1);
	*slot = value;
	return (1);
}

static int	parse_color_line(int *slot, char *trimmed, const char *id)
{
	int	id_len;
	int	idx;
	int	color;

	if (!line_starts_with(trimmed, id))
		return (0);
	if (*slot != -1)
		return (ft_printf("Error\nDuplicate config identifier: %s\n", id), -1);
	id_len = ft_strlen((char *)id);
	idx = id_len;
	while (trimmed[idx] && parser_is_space_char(trimmed[idx]))
		idx++;
	if (!trimmed[idx])
		return (ft_printf("Error\nMissing RGB value for %s\n", id), -1);
	color = parser_parse_rgb(trimmed + idx);
	if (color == -1)
		return (ft_printf("Error\nInvalid RGB format for %s\n", id), -1);
	*slot = color;
	return (1);
}

int	parser_parse_config_line(t_cub *cub, char *line)
{
	char	*trimmed;
	int		status;

	trimmed = ft_strtrim(line, " \t\r\n");
	if (!trimmed)
		return (-1);
	if (!*trimmed)
		return (free(trimmed), 0);
	status = parse_texture_line(&cub->no_texture, trimmed, "NO");
	if (status == 0)
		status = parse_texture_line(&cub->so_texture, trimmed, "SO");
	if (status == 0)
		status = parse_texture_line(&cub->we_texture, trimmed, "WE");
	if (status == 0)
		status = parse_texture_line(&cub->ea_texture, trimmed, "EA");
	if (status == 0)
		status = parse_color_line(&cub->floor_color, trimmed, "F");
	if (status == 0)
		status = parse_color_line(&cub->ceiling_color, trimmed, "C");
	return (free(trimmed), status);
}

int	parser_is_config_complete(t_cub *cub)
{
	return (cub->no_texture && cub->so_texture && cub->we_texture
		&& cub->ea_texture && cub->floor_color != -1
		&& cub->ceiling_color != -1);
}
