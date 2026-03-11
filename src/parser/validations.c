#include "../../include/cub3d.h"

// Valida que un carácter sea válido en el mapa
static int	is_valid_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S' || 
			c == 'E' || c == 'W' || c == ' ');
}

// Valida que todos los caracteres del mapa sean válidos
int	validate_map_chars(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < cub->map_height)
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (!is_valid_char(cub->map[i][j]))
			{
				ft_printf("Error\nInvalid character '%c' in map at [%d][%d]\n", 
					cub->map[i][j], i, j);
				return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

// Valida que los bordes del mapa sean todos '1' o ' '
static int	check_first_last_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != '1' && line[i] != ' ')
			return (0);
		i++;
	}
	return (1);
}

// Valida que los bordes laterales sean '1' o ' '
static int	check_side_walls(char *line)
{
	int		i;
	int		len;

	len = ft_strlen(line);
	if (len == 0)
		return (0);
	
	// Primer carácter no espacio debe ser '1'
	i = 0;
	while (line[i] == ' ')
		i++;
	if (line[i] != '1')
		return (0);
	
	// Último carácter no espacio debe ser '1'
	i = len - 1;
	while (i >= 0 && line[i] == ' ')
		i--;
	if (i < 0 || line[i] != '1')
		return (0);
	
	return (1);
}

// Valida que el mapa esté cerrado por paredes
int	validate_map_borders(t_cub *cub)
{
	int	i;

	if (cub->map_height < 3)
		return (ft_printf("Error\nMap too small (min 3 lines)\n"), 0);
	
	// Validar primera línea
	if (!check_first_last_line(cub->map[0]))
		return (ft_printf("Error\nFirst line must be all walls\n"), 0);
	
	// Validar última línea
	if (!check_first_last_line(cub->map[cub->map_height - 1]))
		return (ft_printf("Error\nLast line must be all walls\n"), 0);
	
	// Validar bordes laterales
	i = 1;
	while (i < cub->map_height - 1)
	{
		if (!check_side_walls(cub->map[i]))
		{
			ft_printf("Error\nMap not closed at line %d\n", i);
			return (0);
		}
		i++;
	}
	
	return (1);
}

// Flood fill para verificar que el mapa es válido (cerrado)
static void	flood_fill(char **map_copy, int x, int y, int height)
{
	int	width;

	if (x < 0 || x >= height)
		return ;
	if (!map_copy[x] || y < 0)
		return ;
	width = ft_strlen(map_copy[x]);
	if (y >= width)
		return ;
	if (map_copy[x][y] == '1' || map_copy[x][y] == 'X')
		return ;
	if (map_copy[x][y] == ' ')
	{
		// Si llegamos a un espacio, el mapa está abierto
		map_copy[x][y] = 'E'; // Error
		return ;
	}
	
	map_copy[x][y] = 'X'; // Marcar como visitado
	
	// Recursión en las 4 direcciones
	flood_fill(map_copy, x + 1, y, height);
	flood_fill(map_copy, x - 1, y, height);
	flood_fill(map_copy, x, y + 1, height);
	flood_fill(map_copy, x, y - 1, height);
}

// Crea una copia del mapa para flood fill
static char	**copy_map(t_cub *cub)
{
	char	**map_copy;
	int		i;

	map_copy = malloc(sizeof(char *) * (cub->map_height + 1));
	if (!map_copy)
		return (NULL);
	i = 0;
	while (i < cub->map_height)
	{
		map_copy[i] = ft_strdup(cub->map[i]);
		if (!map_copy[i])
		{
			while (--i >= 0)
				free(map_copy[i]);
			free(map_copy);
			return (NULL);
		}
		i++;
	}
	map_copy[i] = NULL;
	return (map_copy);
}

// Libera la copia del mapa
static void	free_map_copy(char **map_copy, int height)
{
	int	i;

	i = 0;
	while (i < height)
	{
		free(map_copy[i]);
		i++;
	}
	free(map_copy);
}

// Valida que el mapa sea cerrado usando flood fill
int	validate_map_closed(t_cub *cub)
{
	char	**map_copy;
	int		i;
	int		j;

	map_copy = copy_map(cub);
	if (!map_copy)
		return (ft_printf("Error\nMemory allocation failed\n"), 0);
	
	// Hacer flood fill desde la posición del jugador
	flood_fill(map_copy, (int)cub->pos_x, (int)cub->pos_y, cub->map_height);
	
	// Verificar si se encontró algún error (llegó a un espacio)
	i = 0;
	while (i < cub->map_height)
	{
		j = 0;
		while (map_copy[i][j])
		{
			if (map_copy[i][j] == 'E')
			{
				ft_printf("Error\nMap is not closed (spaces reachable from player)\n");
				free_map_copy(map_copy, cub->map_height);
				return (0);
			}
			j++;
		}
		i++;
	}
	
	free_map_copy(map_copy, cub->map_height);
	return (1);
}

// Función principal que valida todo el mapa
int	validate_map(t_cub *cub)
{
	if (!validate_map_chars(cub))
		return (0);
	if (!validate_map_borders(cub))
		return (0);
	if (!validate_map_closed(cub))
		return (0);
	return (1);
}
