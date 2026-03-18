#include "../../include/cub3d.h"

// Valida que un carácter sea válido en el mapa
static int	is_valid_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S' || 
			c == 'E' || c == 'W' || c == ' ');
}

// Valida que todos los caracteres del mapa sean válidos
// Las líneas vacías (solo espacios) están permitidas - separan islas
int	validate_map_chars(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < cub->map_height)
	{
		// Permitir líneas vacías o con solo espacios (separan islas)
		if (!cub->map[i])
		{
			ft_printf("Error\nInternal parser error: null map row at index %d\n", i);
			return (0);
		}
		
		j = 0;
		while (cub->map[i][j])
		{
			if (!is_valid_char(cub->map[i][j]))
			{
				ft_printf("Error\nInvalid map character '%c' at [%d][%d] (allowed: 0,1,N,S,E,W,space)\n", 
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
		return (1);  // Línea vacía es válida (separa islas)
	
	// Si la línea solo tiene espacios, es válida (separa islas)
	i = 0;
	while (i < len && line[i] == ' ')
		i++;
	if (i == len)
		return (1);  // Solo espacios, válida
	
	// Si hay contenido, el primer carácter no espacio debe ser '1'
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
		return (ft_printf("Error\nMap must have at least 3 rows\n"), 0);
	
	// Validar primera línea
	if (!check_first_last_line(cub->map[0]))
		return (ft_printf("Error\nTop border must contain only walls ('1') or spaces\n"), 0);
	
	// Validar última línea
	if (!check_first_last_line(cub->map[cub->map_height - 1]))
		return (ft_printf("Error\nBottom border must contain only walls ('1') or spaces\n"), 0);
	
	// Validar bordes laterales
	i = 1;
	while (i < cub->map_height - 1)
	{
		if (!check_side_walls(cub->map[i]))
		{
			ft_printf("Error\nMap side border is open at row %d\n", i);
			return (0);
		}
		i++;
	}
	
	return (1);
}

// Flood fill para verificar que una isla está cerrada
// Retorna 1 si la isla está cerrada, 0 si está abierta
static int	flood_fill(char **map_copy, int x, int y, int height)
{
	int	width;
	int	result;

	// Si estamos fuera de los límites del mapa, está abierto
	if (x < 0 || x >= height)
		return (0);
	if (!map_copy[x])
		return (0);
	
	width = ft_strlen(map_copy[x]);
	
	// Si la posición y está fuera de la línea actual, verificar
	if (y < 0 || y >= width)
	{
		// Si la línea está vacía o y está fuera, necesitamos verificar si es un borde válido
		// Si estamos en una línea válida pero y >= width, podría ser un espacio implícito
		if (y >= width && width > 0)
		{
			// Posición más allá del final de la línea - tratarla como espacio
			// Esto es válido solo si es un borde (debe estar rodeado de paredes)
			return (0);
		}
		return (0);
	}
	
	// Si es una pared o ya visitado, OK
	if (map_copy[x][y] == '1' || map_copy[x][y] == 'X')
		return (1);
	
	// Si llegamos a un espacio, el mapa está abierto
	if (map_copy[x][y] == ' ')
		return (0);
	
	// Marcar como visitado
	map_copy[x][y] = 'X';
	
	// Recursión en las 4 direcciones - todas deben estar cerradas
	result = flood_fill(map_copy, x + 1, y, height);
	if (!result)
		return (0);
	result = flood_fill(map_copy, x - 1, y, height);
	if (!result)
		return (0);
	result = flood_fill(map_copy, x, y + 1, height);
	if (!result)
		return (0);
	result = flood_fill(map_copy, x, y - 1, height);
	if (!result)
		return (0);
	
	return (1);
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
// Verifica cada isla (área caminable) individualmente
int	validate_map_closed(t_cub *cub)
{
	char	**map_copy;
	int		i;
	int		j;

	map_copy = copy_map(cub);
	if (!map_copy)
		return (ft_printf("Error\nMemory allocation failed while validating map closure\n"), 0);
	
	// Verificar TODAS las posiciones caminables (cada isla por separado)
	i = 0;
	while (i < cub->map_height)
	{
		j = 0;
		while (map_copy[i] && map_copy[i][j])
		{
			// Si encontramos una posición no visitada que es caminable
			if (map_copy[i][j] == '0' || map_copy[i][j] == 'N' || 
				map_copy[i][j] == 'S' || map_copy[i][j] == 'E' || 
				map_copy[i][j] == 'W')
			{
				// Validar esta isla con flood fill
				if (!flood_fill(map_copy, i, j, cub->map_height))
				{
					ft_printf("Error\nMap is open near [%d][%d] (gap detected)\n", i, j);
					free_map_copy(map_copy, cub->map_height);
					return (0);
				}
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
