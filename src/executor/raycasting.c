/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 13:43:44 by jose-daf          #+#    #+#             */
/*   Updated: 2026/03/24 19:11:19 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	init_ray(t_cub *cub, t_ray *ray, int x)
{
	double	cam_x;

	cam_x = 2 * x / (double)WIDTH - 1;
	ray->ra_dir_x = cub->dir_x + cub->plane_x * cam_x;
	ray->ra_dir_y = cub->dir_y + cub->plane_y * cam_x;
	ray->map_x = (int)cub->pos_x;
	ray->map_y = (int)cub->pos_y;
	ray->delta_dist_x = fabs(1 / ray->ra_dir_x);
	ray->delta_dist_y = fabs(1 / ray->ra_dir_y);
}

static void	set_step(t_cub *cub, t_ray *ray)
{
	if (ray->ra_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (cub->pos_x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - cub->pos_x)
			* ray->delta_dist_x;
	}
	if (ray->ra_dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (cub->pos_y - ray->map_y)
			* ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - cub->pos_y)
			* ray->delta_dist_y;
	}
}

static void	perform_dda(t_cub *cub, t_ray *ray)
{
	int	hit;

	hit = 0;
	while (hit == 0)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (cub->map[ray->map_x][ray->map_y] == '1')
			hit = 1;
	}
	if (ray->side == 0)
		ray->perp_dist = (ray->side_dist_x - ray->delta_dist_x);
	else
		ray->perp_dist = (ray->side_dist_y - ray->delta_dist_y);
}

/* uint32_t	get_pixel_color(mlx_texture_t *tex, uint32_t x, uint32_t y)
{
	uint8_t	*pixel;

	if (x >= tex->width || y >= tex->height)
		return (0);
	pixel = &tex->pixels[(y * tex->width + x) * sizeof(uint32_t)];
	return (pixel[0] << 24 | pixel[1] << 16 | pixel[2] << 8 | pixel[3]);
} */

void	draw_background(t_cub *cub)
{
	uint32_t	x;
	uint32_t	y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			if (y < HEIGHT / 2)
				mlx_put_pixel(cub->img, x, y, cub->ceiling_color);
			else
				mlx_put_pixel(cub->img, x, y, cub->floor_color);
			x++;
		}
		y++;
	}
}

void	draw_walls(t_cub *cub)
{
	t_ray	ray;
	int		x;
	int		y;
	double	step;
	double	tex_pos;

	x = -1;
	while (x++ < WIDTH)
	{
		init_ray(cub, &ray, x);
		set_step(cub, &ray);
		perform_dda(cub, &ray);
		calculate_line(&ray, cub);
		step = 1.0 * cub->textures[ray.tex]->height / ray.line_h;
		tex_pos = (ray.draw_start - HEIGHT / 2 + ray.line_h / 2) * step;
		y = ray.draw_start;
		while (y < ray.draw_end)
		{
			ray.tex_y = (int)tex_pos % cub->textures[ray.tex]->height;
			tex_pos += step;
			mlx_put_pixel(cub->img, x, y,
				get_pixel_color(cub->textures[ray.tex], ray.tex_x, ray.tex_y));
			y++;
		}
	}
}
