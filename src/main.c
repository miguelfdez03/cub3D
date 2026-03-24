/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miguel-f <miguel-f@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:52:48 by jose-daf          #+#    #+#             */
/*   Updated: 2026/03/24 19:40:46 by miguel-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	hook_principal(void	*param)
{
	t_cub	*cub;

	cub = (t_cub *)param;
	draw_background(cub);
	draw_walls(cub);
}

static int	load_textures(t_cub *cub)
{
	cub->textures[0] = mlx_load_png(cub->no_texture);
	if (!cub->textures[0])
		return (ft_printf("Error\nFailed NO texture: %s\n",
				cub->no_texture), 0);
	cub->textures[1] = mlx_load_png(cub->so_texture);
	if (!cub->textures[1])
		return (ft_printf("Error\nFailed SO texture: %s\n",
				cub->so_texture), 0);
	cub->textures[2] = mlx_load_png(cub->we_texture);
	if (!cub->textures[2])
		return (ft_printf("Error\nFailed WE texture: %s\n",
				cub->we_texture), 0);
	cub->textures[3] = mlx_load_png(cub->ea_texture);
	if (!cub->textures[3])
		return (ft_printf("Error\nFailed EA texture: %s\n",
				cub->ea_texture), 0);
	return (1);
}

static void	init_cub_struct(t_cub *cub)
{
	int	i;

	cub->no_texture = NULL;
	cub->so_texture = NULL;
	cub->we_texture = NULL;
	cub->ea_texture = NULL;
	cub->map = NULL;
	cub->map_width = 0;
	cub->map_height = 0;
	cub->floor_color = -1;
	cub->ceiling_color = -1;
	cub->mlx = NULL;
	cub->img = NULL;
	i = 0;
	while (i < 4)
		cub->textures[i++] = NULL;
}

static int	start_engine(t_cub *cub)
{
	cub->mlx = mlx_init(WIDTH, HEIGHT, "cub3D", true);
	if (!cub->mlx)
		return (0);
	mlx_set_setting(MLX_STRETCH_IMAGE, true);
	cub->img = mlx_new_image(cub->mlx, WIDTH, HEIGHT);
	if (!cub->img || (mlx_image_to_window(cub->mlx, cub->img, 0, 0) < 0))
	{
		mlx_terminate(cub->mlx);
		return (0);
	}
	mlx_loop_hook(cub->mlx, &hook_principal, cub);
	mlx_loop_hook(cub->mlx, &key_hook, cub);
	mlx_loop(cub->mlx);
	mlx_terminate(cub->mlx);
	return (1);
}

int	main(int argc, char **argv)
{
	t_cub	cub;

	if (argc != 2)
		return (ft_printf("Error\nUsage: ./cub3D <map.cub>\n"), 1);
	init_cub_struct(&cub);
	if (!parse_cub_file(&cub, argv[1]) || !load_textures(&cub))
	{
		free_cub_data(&cub);
		return (1);
	}
	if (!start_engine(&cub))
	{
		ft_printf("Error\nMLX initialization failed\n");
		free_cub_data(&cub);
		return (1);
	}
	free_cub_data(&cub);
	return (0);
}
