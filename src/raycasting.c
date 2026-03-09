/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 17:24:48 by jose-daf          #+#    #+#             */
/*   Updated: 2026/03/09 16:21:07 by jose-daf         ###   ########.fr       */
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
	if (ray->side == 0)//calculamos la distancia perpendicular
		ray->perp_dist = (ray->side_dist_x - ray->delta_dist_x);
	else
		ray->perp_dist = (ray->side_dist_y - ray->delta_dist_y);
	if (ray->side == 0)//calculamos la pos donde impacta en el muro
		ray->wall_x = cub->pos_y + ray->perp_dist * ray->ra_dir_y;
	else
		ray->wall_x = cub->pos_x + ray->perp_dist * ray->ra_dir_x;
	ray->wall_x -= floor(ray->wall_x);
}

static void	calculate_line(t_ray *ray, t_cub *cub)//calcula las distancias, si esta lejos linea pequeña y si esta cerca lo dibuja grande
{
	int	tex_width = 0;
	ray->line_h = (int)(HEIGHT / ray->perp_dist);//calculamos la altura
	ray->draw_start = -ray->line_h / 2 + HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_h / 2 + HEIGHT / 2;
	if (ray->draw_end >= HEIGHT)
		ray->draw_end = HEIGHT - 1;
	//int	tex_width = 64;
	if (ray->side == 0)//choca en pared vertical(este/oeste)
		ray->wall_x = cub->pos_y + ray->perp_dist * ray->ra_dir_y;
	else//choca pared horizontal(norte/sur)
		ray->wall_x = cub->pos_x + ray->perp_dist * ray->ra_dir_x;
	ray->wall_x -= floor(ray->wall_x);
	//ray->tex_x = (int)(ray->wall_x * (double)tex_width);
	ray->tex_x = (int)(ray->wall_x * (double)cub->textures[0]->width);
	if (ray->side == 0 && ray->ra_dir_x > 0)//espejo
		ray->tex_x = tex_width - ray->tex_x - 1;
	if (ray->side == 1 && ray->ra_dir_y < 0)
		ray->tex_x = tex_width - ray->tex_x - 1;
}
//tex_x es fijo para toda la linea vertical que se pinta

uint32_t	get_pixel_color(mlx_texture_t *tex, uint32_t x, uint32_t y)
{
	uint8_t	*pixel;

	if (x >= tex->width || y >= tex->height)
		return (0);
	pixel = &tex->pixels[(y * tex->width + x) * sizeof(uint32_t)];
	return (pixel[0] << 24 | pixel[1] << 16 | pixel[2] << 8 | pixel[3]);
}

void	draw_background(t_cub *cub)//pinta suelo y cielo de manera dinamica
{
	uint32_t	x;
	uint32_t	y;
	uint32_t	color_ceiling;
	uint32_t	color_floor;

	color_ceiling = 0x33ABFFFF;
	color_floor = 0x4B4B4BFF;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			if (y < HEIGHT / 2)
				mlx_put_pixel(cub->img, x, y, color_ceiling);
			else
				mlx_put_pixel(cub->img, x, y, color_floor);
			x++;
		}
		y++;
	}
}

void	draw_walls(t_cub *cub)//junta todo y pinta los pixeles
{
	t_ray	ray;
	int		x;
	int		y;
	double	step;
	double	tex_pos;

	x = 0;
	while (x < WIDTH)
	{
		init_ray(cub, &ray, x);
		set_step(cub, &ray);
		perform_dda(cub, &ray);
		calculate_line(&ray, cub);
		/* color = 0xFF0000FF;
		if (ray.side == 1)
			color = 0xAA0000FF; */
		step = 1.0 * cub->textures[0]->height / ray.line_h;//calculamos la posicion inicial de la textura
		tex_pos = (ray.draw_start - HEIGHT / 2 + ray.line_h / 2) * step;
		y = ray.draw_start;
		while (y < ray.draw_end)
		{
			//mlx_put_pixel(cub->img, x, y, color);
			ray.tex_y = (int)tex_pos % cub->textures[0]->height;//obtenemos la Y de la textura y nos aseguramos de no pasarnos del alto
			tex_pos += step;
			mlx_put_pixel(cub->img, x, y, get_pixel_color(cub->textures[0], ray.tex_x, ray.tex_y));//cambiando ra.tex por ray.tex_x
			y++;
		}
		x++;
	}
}
