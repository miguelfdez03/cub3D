/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 13:39:07 by jose-daf          #+#    #+#             */
/*   Updated: 2026/03/24 19:11:19 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	rotate_player(t_cub	*cub, double rot_speed)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = cub->dir_x;
	cub->dir_x = cub->dir_x * cos(rot_speed) - cub->dir_y * sin(rot_speed);
	cub->dir_y = old_dir_x * sin(rot_speed) + cub->dir_y * cos(rot_speed);
	old_plane_x = cub->plane_x;
	cub->plane_x = cub->plane_x * cos(rot_speed)
		- cub->plane_y * sin(rot_speed);
	cub->plane_y = old_plane_x * sin(rot_speed)
		+ cub->plane_y * cos(rot_speed);
}

static void	move_player(t_cub *cub, double move_x, double move_y)
{
	double	dist;

	dist = 0.001;
	if (move_x > 0)
	{
		if (cub->map[(int)(cub->pos_x + move_x + dist)][(int)cub->pos_y] != '1')
			cub->pos_x += move_x;
	}
	else if (move_x < 0)
	{
		if (cub->map[(int)(cub->pos_x + move_x - dist)][(int)cub->pos_y] != '1')
			cub->pos_x += move_x;
	}
	if (move_y > 0)
	{
		if (cub->map[(int)cub->pos_x][(int)(cub->pos_y + move_y + dist)] != '1')
			cub->pos_y += move_y;
	}
	else if (move_y < 0)
	{
		if (cub->map[(int)cub->pos_x][(int)(cub->pos_y + move_y - dist)] != '1')
			cub->pos_y += move_y;
	}
}

void	key_hook(void *param)
{
	t_cub	*cub;
	double	m_s;
	double	r_s;

	cub = (t_cub *)param;
	m_s = 0.05;
	r_s = 0.03;
	if (mlx_is_key_down(cub->mlx, MLX_KEY_ESCAPE))
		mlx_close_window(cub->mlx);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_W))
		move_player(cub, cub->dir_x * m_s, cub->dir_y * m_s);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_S))
		move_player(cub, -cub->dir_x * m_s, -cub->dir_y * m_s);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_A))
		move_player(cub, -cub->plane_x * m_s, -cub->plane_y * m_s);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_D))
		move_player(cub, cub->plane_x * m_s, cub->plane_y * m_s);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_LEFT))
		rotate_player(cub, r_s);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_RIGHT))
		rotate_player(cub, -r_s);
}
