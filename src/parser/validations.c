/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validations.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 19:13:11 by miguel-f          #+#    #+#             */
/*   Updated: 2026/03/24 19:22:09 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	validate_map(t_cub *cub)
{
	if (!validate_map_chars(cub))
		return (0);
	if (!validate_map_borders(cub))
		return (0);
	if (!validate_map_closed(cub))
		return (0);
	return (1);
}
