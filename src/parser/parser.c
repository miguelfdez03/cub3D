#include "../../include/cub3d.h"

// Libera toda la memoria parseada
void	free_cub_data(t_cub *cub)
{
	int	i;

	if (cub->no_texture)
		free(cub->no_texture);
	if (cub->so_texture)
		free(cub->so_texture);
	if (cub->we_texture)
		free(cub->we_texture);
	if (cub->ea_texture)
		free(cub->ea_texture);
	if (cub->map)
	{
		i = 0;
		while (i < cub->map_height)
		{
			free(cub->map[i]);
			i++;
		}
		free(cub->map);
	}
	// Liberar texturas MLX
	i = 0;
	while (i < 4)
	{
		if (cub->textures[i])
			mlx_delete_texture(cub->textures[i]);
		i++;
	}
}

// Convierte "255,100,50" a formato 0xRRGGBBAA
static int	parse_rgb(char *str)
{
	char	**split;
	int		rgb[3];
	int		i;

	split = ft_split(str, ',');
	if (!split)
		return (-1);
	i = 0;
	while (i < 3 && split[i])
	{
		rgb[i] = ft_atoi(split[i]);
		if (rgb[i] < 0 || rgb[i] > 255)
		{
			i = 0;
			while (split[i])
				free(split[i++]);
			free(split);
			return (-1);
		}
		i++;
	}
	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
	// Formato RGBA (el último byte FF es alpha)
	return ((rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8) | 0xFF);
}

// Parsea una línea de configuración y retorna 1 si fue válida, 0 si vacía, -1 si error
static int	parse_config_line(t_cub *cub, char *line)
{
	char	*trimmed;

	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed || trimmed[0] == '\0')
		return (free(trimmed), 0);
	if (ft_strncmp(trimmed, "NO ", 3) == 0)
	{
		if (!cub->no_texture)
			cub->no_texture = ft_strtrim(trimmed + 3, " \t\n");
		return (free(trimmed), 1);
	}
	else if (ft_strncmp(trimmed, "SO ", 3) == 0)
	{
		if (!cub->so_texture)
			cub->so_texture = ft_strtrim(trimmed + 3, " \t\n");
		return (free(trimmed), 1);
	}
	else if (ft_strncmp(trimmed, "WE ", 3) == 0)
	{
		if (!cub->we_texture)
			cub->we_texture = ft_strtrim(trimmed + 3, " \t\n");
		return (free(trimmed), 1);
	}
	else if (ft_strncmp(trimmed, "EA ", 3) == 0)
	{
		if (!cub->ea_texture)
			cub->ea_texture = ft_strtrim(trimmed + 3, " \t\n");
		return (free(trimmed), 1);
	}
	else if (ft_strncmp(trimmed, "F ", 2) == 0)
	{
		if (cub->floor_color == -1)
			cub->floor_color = parse_rgb(trimmed + 2);
		return (free(trimmed), 1);
	}
	else if (ft_strncmp(trimmed, "C ", 2) == 0)
	{
		if (cub->ceiling_color == -1)
			cub->ceiling_color = parse_rgb(trimmed + 2);
		return (free(trimmed), 1);
	}
	return (free(trimmed), 0); // Línea no reconocida (podría ser inicio del mapa)
}

// Cuenta las líneas del mapa
static int	count_map_lines(int fd)
{
	char	*line;
	int		count;
	int		map_started;

	count = 0;
	map_started = 0;
	line = get_next_line(fd);
	while (line)
	{
		// Saltar líneas vacías ANTES de que empiece el mapa
		if (!map_started && line[0] == '\n')
		{
			free(line);
			line = get_next_line(fd);
			continue;
		}
		// Una vez que encontramos una línea no vacía, el mapa ha empezado
		map_started = 1;
		// Contar todas las líneas (incluyendo vacías dentro del mapa)
		count++;
		free(line);
		line = get_next_line(fd);
	}
	return (count);
}

// Lee el mapa del archivo
static int	read_map(t_cub *cub, int fd)
{
	char	*line;
	int		i;
	int		map_started;
	size_t	len;

	cub->map = malloc(sizeof(char *) * (cub->map_height + 1));
	if (!cub->map)
		return (0);
	i = 0;
	map_started = 0;
	line = get_next_line(fd);
	while (line && i < cub->map_height)
	{
		// Saltar líneas vacías ANTES de que empiece el mapa
		if (!map_started && line[0] == '\n')
		{
			free(line);
			line = get_next_line(fd);
			continue;
		}
		map_started = 1;
		
		len = ft_strlen(line);
		if (line[len - 1] == '\n')
			line[len - 1] = '\0';
		
		// Incluir líneas vacías como cadenas vacías en el mapa
		// Esto permite detectar huecos en la validación
		cub->map[i] = line;
		if ((int)ft_strlen(line) > cub->map_width)
			cub->map_width = ft_strlen(line);
		i++;
		
		line = get_next_line(fd);
	}
	while (line)
		free(line), line = get_next_line(fd);
	cub->map[i] = NULL;
	return (1);
}

// Configura la dirección del jugador según N/S/E/W
static void	set_player_direction(t_cub *cub, char dir)
{
	if (dir == 'N')
	{
		cub->dir_x = -1.0;
		cub->dir_y = 0.0;
		cub->plane_x = 0.0;
		cub->plane_y = 0.66;
	}
	else if (dir == 'S')
	{
		cub->dir_x = 1.0;
		cub->dir_y = 0.0;
		cub->plane_x = 0.0;
		cub->plane_y = -0.66;
	}
	else if (dir == 'E')
	{
		cub->dir_x = 0.0;
		cub->dir_y = 1.0;
		cub->plane_x = 0.66;
		cub->plane_y = 0.0;
	}
	else if (dir == 'W')
	{
		cub->dir_x = 0.0;
		cub->dir_y = -1.0;
		cub->plane_x = -0.66;
		cub->plane_y = 0.0;
	}
}

// Encuentra al jugador en el mapa y configura su posición
static int	find_player(t_cub *cub)
{
	int		i;
	int		j;
	int		found;

	found = 0;
	i = 0;
	while (i < cub->map_height)
	{
		j = 0;
		while (cub->map[i][j])
		{
			if (cub->map[i][j] == 'N' || cub->map[i][j] == 'S' ||
				cub->map[i][j] == 'E' || cub->map[i][j] == 'W')
			{
				if (found)
					return (ft_printf("Error\nMultiple players in map\n"), 0);
				cub->pos_x = i + 0.5;
				cub->pos_y = j + 0.5;
				set_player_direction(cub, cub->map[i][j]);
				cub->map[i][j] = '0'; // Convertir a espacio vacío
				found = 1;
			}
			j++;
		}
		i++;
	}
	if (!found)
		return (ft_printf("Error\nNo player (N/S/E/W) found in map\n"), 0);
	return (1);
}

// Normaliza las líneas del mapa rellenando con espacios hasta map_width
static void	normalize_map_lines(t_cub *cub)
{
	int		i;
	int		j;
	int		len;
	char	*new_line;

	i = 0;
	while (i < cub->map_height)
	{
		len = ft_strlen(cub->map[i]);
		if (len < cub->map_width)
		{
			new_line = malloc(cub->map_width + 1);
			if (!new_line)
				return ;
			j = 0;
			while (j < len)
			{
				new_line[j] = cub->map[i][j];
				j++;
			}
			while (j < cub->map_width)
			{
				new_line[j] = ' ';
				j++;
			}
			new_line[j] = '\0';
			free(cub->map[i]);
			cub->map[i] = new_line;
		}
		i++;
	}
}

// Función principal que parsea el archivo .cub
int	parse_cub_file(t_cub *cub, char *filename)
{
	int		fd;
	char	*line;
	int		config_count;

	// Verificar extensión .cub
	if (!filename || ft_strlen(filename) < 4 || 
		ft_strncmp(filename + ft_strlen(filename) - 4, ".cub", 4) != 0)
		return (ft_printf("Error\nFile must have .cub extension\n"), 0);
	
	// Inicializar campos
	cub->floor_color = -1;
	cub->ceiling_color = -1;
	cub->map_width = 0;
	
	// PRIMERA PASADA: parsear configuración y contar líneas del mapa
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_putstr_fd("Error\nCannot open file\n", 2), 0);
	
	config_count = 0;
	while (config_count < 6)
	{
		line = get_next_line(fd);
		if (!line)
			return (ft_printf("Error\nMissing configuration in file\n"), close(fd), 0);
		if (parse_config_line(cub, line) == 1)
			config_count++;
		free(line);
	}
	
	// Verificar que todo está completo
	if (!cub->no_texture || !cub->so_texture || !cub->we_texture || 
		!cub->ea_texture || cub->floor_color == -1 || cub->ceiling_color == -1)
		return (ft_printf("Error\nIncomplete configuration\n"), close(fd), 0);
	
	// Contar líneas del mapa
	cub->map_height = count_map_lines(fd);
	close(fd);
	
	if (cub->map_height == 0)
		return (ft_printf("Error\nNo hay mapa en el archivo\n"), 0);
	
	// SEGUNDA PASADA: leer el mapa
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_putstr_fd("Error\nCannot open file\n", 2), 0);
	
	// Saltar las líneas de configuración
	config_count = 0;
	while (config_count < 6)
	{
		line = get_next_line(fd);
		if (parse_config_line(cub, line) == 1)
			config_count++;
		free(line);
	}
	
	// Leer el mapa
	if (!read_map(cub, fd))
		return (ft_printf("Error\nCould not read map\n"), close(fd), 0);
	
	close(fd);
	
	// Normalizar líneas del mapa (rellenar con espacios hasta map_width)
	normalize_map_lines(cub);
	
	// Encontrar al jugador y configurar su posición/dirección
	if (!find_player(cub))
		return (0);
	
	// Validar el mapa
	if (!validate_map(cub))
		return (0);
	
	return (1);
}
