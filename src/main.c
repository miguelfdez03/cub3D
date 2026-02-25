/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 16:45:28 by jose-daf          #+#    #+#             */
/*   Updated: 2026/02/25 12:10:12 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	draw_background(t_cub *cub) //pinta techo y suelo
{
	int	x;
	int	y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < HEIGHT)
		{
			if (y < HEIGHT)
				mlx_put_pixel(cub->img, x, y, 0x333333FF);//gris para el "techo"
			else
				mlx_put_pixel(cub->img, x, y, 0x111111FF);//gris de suelo
			x++;
		}
		y++;
	}
}

void	hook_principal(void	*param)//esto lo llama la MLX para cada frame
{
	t_cub	*cub;

	cub = (t_cub *)param;
	draw_background(cub);
	draw_walls(cub);
}

void	init_map(t_cub *cub)// esto es un mapa de prueba(24x24)
{
	int	i;
	int	j;

	i = 0;
	while (i < 24)
	{
		j = 0;
		while (j < 24)
		{
			if (i == 0 || i == 23 || j == 0 || j == 23)
				cub->map[i][j] = 1;
			else
				cub->map[i][j] = 0;
			j++;
		}
		i++;
	}
	cub->map[10][10] = 1; // Un pilar en el medio para probar
}

int	main(void)
{
	t_cub	cub;

	cub.pos_x = 12.0;
	cub.pos_y = 12.0;
	cub.dir_x = -1.0;
	cub.dir_y = 0.0;
	cub.plane_x = 0.0;
	cub.plane_y = 0.66;
	init_map(&cub);
	cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", true);
	if (!cub.mlx)
		return (1);
	cub.img = mlx_new_image(cub.mlx, WIDTH, HEIGHT);
	if (!cub.img || (mlx_image_to_window(cub.mlx, cub.img, 0, 0) < 0))
		return (1);
	cub.textures[0] = mlx_load_png("./image/wall.png");
	if (!cub.textures[0])
		return (1);
	mlx_loop_hook(cub.mlx, &hook_principal, &cub);
	mlx_loop_hook(cub.mlx, &key_hook, &cub);
	mlx_loop(cub.mlx);
	mlx_terminate(cub.mlx);
	return (0);
}
