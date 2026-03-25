/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 20:20:00 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/25 17:20:59 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	parser_is_space_char(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\r'
		|| c == '\v' || c == '\f');
}

int	parser_is_blank_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (!parser_is_space_char(line[i]))
			return (0);
		i++;
	}
	return (1);
}

void	parser_strip_trailing_newline(char *line)
{
	int	len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
}

int	parser_is_valid_cub_filename(const char *filename)
{
	const char	*base;
	const char	*ext;
	int			len;

	if (!filename)
		return (0);
	base = filename;
	while (*filename)
	{
		if (*filename == '/')
			base = filename + 1;
		filename++;
	}
	len = ft_strlen((char *)base);
	if (len <= 4 || base[0] == '.')
		return (0);
	ext = ft_strnstr(base, ".cub", len);
	if (!ext || ft_strncmp(base + (len - 4), ".cub", 4) != 0)
		return (0);
	if (ft_strnstr(ext + 4, ".cub", len - (ext - base) - 4))
		return (0);
	return (1);
}
