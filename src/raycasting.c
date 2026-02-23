/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 17:24:48 by jose-daf          #+#    #+#             */
/*   Updated: 2026/02/23 18:00:21 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

static void	init_ray(t_cub *cub, t_ray *ray, int x)//le dice al laser a donde apuntar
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

static void	set_step(t_cub *cub, t_ray *ray)//mira si el laser va a la izquierda, derecha, arriba o abajo
{
	if (ray->ra_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (cub->pos_x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - cub->pos_x) * ray->delta_dist_x;
	}
	if (ray->ra_dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (cub->pos_y - ray->map_y) * ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - cub->pos_y) * ray->delta_dist_y;
	}
}

static void	perform_dda(t_cub *cub, t_ray *ray)//hace que el laser avance de linea en linea hasta chocar con la pared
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
		if (cub->map[ray->map_x][ray->map_y] > 0)
			hit = 1;
	}
	if (ray->side == 0)
		ray->perp_dist = (ray->side_dist_x - ray->delta_dist_x);
	else
		ray->perp_dist = (ray->side_dist_y - ray->delta_dist_y);
}

static void	calculate_line(t_ray *ray)//calcula las distancias, si esta lejos linea pequeña y si esta cerca lo dibuja grande
{
	ray->line_h = (int)(HEIGHT / ray->perp_dist);
	ray->draw_start = -ray->line_h / 2 + HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_h / 2 + HEIGHT / 2;
	if (ray->draw_end >= HEIGHT)
		ray->draw_end = HEIGHT - 1;
}

void	draw_walls(t_cub *cub)//junta todo y pinta los pixeles
{
	t_ray	ray;
	int		x;
	int		y;
	uint32_t color;

	x = 0;
	while (x < WIDTH)
	{
		init_ray(cub, &ray, x);
		set_step(cub, &ray);
		perform_dda(cub, &ray);
		calculate_line(&ray);
		color = 0xFF0000FF;
		if (ray.side == 1)
			color = 0xAA0000FF;
		y = ray.draw_start;
		while (y < ray.draw_end)
		{
			mlx_put_pixel(cub->img, x, y, color);
			y++;
		}
		x++;
	}
}