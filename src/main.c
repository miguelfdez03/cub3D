#include "../include/cub3d.h"

void	hook_principal(void	*param)//esto lo llama la MLX para cada frame
{
	t_cub	*cub;

	cub = (t_cub *)param;
	draw_background(cub);
	draw_walls(cub);
}

int	load_textures(t_cub *cub)
{
	// Cargar texturas en orden: Norte, Sur, Oeste, Este
	cub->textures[0] = mlx_load_png(cub->no_texture);
	if (!cub->textures[0])
		return (ft_printf("Error\nFailed to load NO texture '%s' (expected readable PNG)\n", cub->no_texture), 0);
	
	cub->textures[1] = mlx_load_png(cub->so_texture);
	if (!cub->textures[1])
		return (ft_printf("Error\nFailed to load SO texture '%s' (expected readable PNG)\n", cub->so_texture), 0);
	
	cub->textures[2] = mlx_load_png(cub->we_texture);
	if (!cub->textures[2])
		return (ft_printf("Error\nFailed to load WE texture '%s' (expected readable PNG)\n", cub->we_texture), 0);
	
	cub->textures[3] = mlx_load_png(cub->ea_texture);
	if (!cub->textures[3])
		return (ft_printf("Error\nFailed to load EA texture '%s' (expected readable PNG)\n", cub->ea_texture), 0);
	
	return (1);
}

/*
// MAPA DE PRUEBA TEMPORAL (YA NO SE USA - AHORA USAMOS EL PARSER)
void	init_map(t_cub *cub)// esto es un mapa de prueba(24x24) temporal
{
	int	i;
	int	j;

	cub->map_height = 24;
	cub->map_width = 24;
	cub->map = malloc(sizeof(char *) * 24);
	i = 0;
	while (i < 9)
	{
		cub->map[i] = malloc(sizeof(char) * 25); // +1 para '\0'
		j = 0;
		while (j < 9)
		{
			if (i == 0 || i == 8 || j == 0 || j == 8)
				cub->map[i][j] = 1;
			else
				cub->map[i][j] = '0';
			j++;
		}
		cub->map[i][24] = '\0';
		i++;
	}
	cub->map[4][4] = 1; // Un pilar en el medio para probar
}
*/

int	main(int argc, char **argv)
{
	t_cub	cub;

	if (argc != 2)
		return (ft_printf("Error\nInvalid arguments: usage is ./cub3D <map_file.cub>\n"), 1);
	
	// Inicializar punteros a NULL
	cub.no_texture = NULL;
	cub.so_texture = NULL;
	cub.we_texture = NULL;
	cub.ea_texture = NULL;
	cub.map = NULL;
	cub.mlx = NULL;
	cub.img = NULL;
	cub.textures[0] = NULL;
	cub.textures[1] = NULL;
	cub.textures[2] = NULL;
	cub.textures[3] = NULL;
	
	// Parsear el archivo .cub
	if (!parse_cub_file(&cub, argv[1]))
	{
		free_cub_data(&cub);
		return (1);
	}

	// Validar/cargar texturas antes de abrir ventana para evitar "flash" en errores
	if (!load_textures(&cub))
	{
		free_cub_data(&cub);
		return (1);
	}
	
	// Inicializar MLX
	mlx_set_setting(MLX_STRETCH_IMAGE, true);
	cub.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", true);
	if (!cub.mlx)
		return (ft_printf("Error\nMLX initialization failed (could not create graphics context/window)\n"), free_cub_data(&cub), 1);
	cub.img = mlx_new_image(cub.mlx, WIDTH, HEIGHT);
	if (!cub.img || (mlx_image_to_window(cub.mlx, cub.img, 0, 0) < 0))
	{
		ft_printf("Error\nFailed to create or attach render image to window\n");
		mlx_terminate(cub.mlx);
		free_cub_data(&cub);
		return (1);
	}
	
	mlx_loop_hook(cub.mlx, &hook_principal, &cub);
	mlx_loop_hook(cub.mlx, &key_hook, &cub);
	mlx_loop(cub.mlx);
	mlx_terminate(cub.mlx);
	free_cub_data(&cub);
	return (0);
}
