/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 18:49:25 by jose-daf          #+#    #+#             */
/*   Updated: 2026/02/24 17:04:21 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

static void	rotate_player(t_cub	*cub, double rot_speed)//rota el vector de direccion y el plano de la camara
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = cub->dir_x;
	cub->dir_x = cub->dir_x * cos(rot_speed) - cub->dir_y * sin(rot_speed);
	cub->dir_y = old_dir_x * sin(rot_speed) + cub->dir_y * cos(rot_speed);
	old_plane_x = cub->plane_x;
	cub->plane_x = cub->plane_x * cos(rot_speed) - cub->plane_y * sin(rot_speed);
	cub->plane_y = cub->plane_x * sin(rot_speed) + cub->plane_y * cos(rot_speed);
}

static void	move_player(t_cub *cub, double move_x, double move_y)//mueve el pj si el destino no es un muro
{
	if (cub->map[(int)(cub->pos_x + move_x)][(int)cub->pos_y] == 0)
		cub->pos_x += move_x;
	if (cub->map[(int)cub->pos_x][(int)(cub->pos_y + move_y)] == 0)
		cub->pos_y += move_y;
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
		move_player(cub, cub->dir_x * m_s, cub->dir_y *m_s);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_S))
		move_player(cub, -cub->dir_x * m_s, -cub->dir_y *m_s);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_A))
		rotate_player(cub, r_s);
	if (mlx_is_key_down(cub->mlx, MLX_KEY_D))
		rotate_player(cub, -r_s);
}
