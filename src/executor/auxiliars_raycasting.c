/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   auxiliars_raycasting.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 15:18:30 by jose-daf          #+#    #+#             */
/*   Updated: 2026/03/24 15:16:51 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	get_texture_side(t_ray *ray);
static void	calculate_texture_x(t_ray *ray, t_cub *cub);

void	calculate_line(t_ray *ray, t_cub *cub)
{
	ray->line_h = (int)(HEIGHT / ray->perp_dist);
	ray->draw_start = -ray->line_h / 2 + HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_h / 2 + HEIGHT / 2;
	if (ray->draw_end >= HEIGHT)
		ray->draw_end = HEIGHT - 1;
	get_texture_side(ray);
	calculate_texture_x(ray, cub);
}

static void	get_texture_side(t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->step_x > 0)
			ray->tex = 3;
		else
			ray->tex = 2;
	}
	else
	{
		if (ray->step_y > 0)
			ray->tex = 1;
		else
			ray->tex = 0;
	}
}

static void	calculate_texture_x(t_ray *ray, t_cub *cub)
{
	if (ray->side == 0)
		ray->wall_x = cub->pos_y + ray->perp_dist * ray->ra_dir_y;
	else
		ray->wall_x = cub->pos_x + ray->perp_dist * ray->ra_dir_x;
	ray->wall_x -= floor(ray->wall_x);
	ray->tex_x = (int)(ray->wall_x * (double)cub->textures[ray->tex]->width);
	if (ray->side == 0 && ray->ra_dir_x > 0)
		ray->tex_x = cub->textures[ray->tex]->width - ray->tex_x - 1;
	if (ray->side == 1 && ray->ra_dir_y < 0)
		ray->tex_x = cub->textures[ray->tex]->width - ray->tex_x - 1;
}

uint32_t	get_pixel_color(mlx_texture_t *tex, uint32_t x, uint32_t y)
{
	uint8_t	*pixel;

	if (x >= tex->width || y >= tex->height)
		return (0);
	pixel = &tex->pixels[(y * tex->width + x) * sizeof(uint32_t)];
	return (pixel[0] << 24 | pixel[1] << 16 | pixel[2] << 8 | pixel[3]);
}
