/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_color.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 20:20:00 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:22:09 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	parse_color_component(const char **str, int *value)
{
	int	result;

	while (**str && parser_is_space_char(**str))
		(*str)++;
	if (!**str || !ft_isdigit(**str))
		return (0);
	result = 0;
	while (**str && ft_isdigit(**str))
	{
		result = (result * 10) + (**str - '0');
		if (result > 255)
			return (0);
		(*str)++;
	}
	while (**str && parser_is_space_char(**str))
		(*str)++;
	*value = result;
	return (1);
}

int	parser_parse_rgb(char *str)
{
	const char	*p;
	int			rgb[3];
	int			i;

	p = str;
	i = 0;
	while (i < 3)
	{
		if (!parse_color_component(&p, &rgb[i]))
			return (-1);
		if (i < 2 && *p++ != ',')
			return (-1);
		i++;
	}
	if (*p != '\0')
		return (-1);
	return ((rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8) | 0xFF);
}
