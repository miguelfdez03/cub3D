#include "../include/cub3d.h"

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
	while (i < 9)
	{
		j = 0;
		while (j < 9)
		{
			if (i == 0 || i == 8 || j == 0 || j == 8)
				cub->map[i][j] = 1;
			else
				cub->map[i][j] = 0;
			j++;
		}
		i++;
	}
	cub->map[4][4] = 1; // Un pilar en el medio para probar
}

int	main(void)
{
	t_cub	cub;

	cub.pos_x = 3.5;
	cub.pos_y = 3.5;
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
	mlx_set_setting(MLX_STRETCH_IMAGE, true);
	mlx_loop_hook(cub.mlx, &hook_principal, &cub);
	mlx_loop_hook(cub.mlx, &key_hook, &cub);
	mlx_loop(cub.mlx);
	mlx_delete_texture(cub.textures[0]);
	mlx_delete_image(cub.mlx, cub.img);
	mlx_terminate(cub.mlx);
	return (0);
}
