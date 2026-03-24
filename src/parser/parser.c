#include "../../include/cub3d.h"

static int	is_space_char(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\r'
		|| c == '\v' || c == '\f');
}

static int	is_blank_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '\n')
			break ;
		if (!is_space_char(line[i]))
			return (0);
		i++;
	}
	return (1);
}

static void	strip_trailing_newline(char *line)
{
	int	len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
}

static int	is_valid_cub_filename(const char *filename)
{
	const char	*base;
	int			len;

	if (!filename)
		return (0);
	base = filename;
	while (*filename)
	{
		if (*filename == '/')
			base = filename + 1;
		filename++;
	}
	len = ft_strlen((char *)base);
	if (len <= 4)
		return (0);
	if (ft_strncmp(base + (len - 4), ".cub", 4) != 0)
		return (0);
	if (base[0] == '.')
		return (0);
	return (1);
}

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

static int	parse_color_component(const char **str, int *value)
{
	int	result;

	while (**str && is_space_char(**str))
		(*str)++;
	if (!**str || !ft_isdigit(**str))
		return (0);
	result = 0;
	while (**str && ft_isdigit(**str))
	{
		result = (result * 10) + (**str - '0');
		if (result > 255)
			return (0);
		(*str)++;
	}
	while (**str && is_space_char(**str))
		(*str)++;
	*value = result;
	return (1);
}

// Convierte "255,100,50" a formato 0xRRGGBBAA con formato estricto
static int	parse_rgb(char *str)
{
	const char	*p;
	int			rgb[3];
	int			i;

	p = str;
	i = 0;
	while (i < 3)
	{
		if (!parse_color_component(&p, &rgb[i]))
			return (-1);
		if (i < 2)
		{
			if (*p != ',')
				return (-1);
			p++;
		}
		i++;
	}
	if (*p != '\0')
		return (-1);
	return ((rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8) | 0xFF);
}

static int	is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S'
		|| c == 'E' || c == 'W' || c == ' ');
}

static int	is_map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (!is_valid_map_char(line[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	append_map_line(t_cub *cub, char *line, int *capacity)
{
	char	**new_map;
	int		i;

	if (*capacity == 0)
	{
		*capacity = 8;
		cub->map = malloc(sizeof(char *) * (*capacity + 1));
		if (!cub->map)
			return (0);
		cub->map[0] = NULL;
	}
	if (cub->map_height >= *capacity)
	{
		new_map = malloc(sizeof(char *) * ((*capacity * 2) + 1));
		if (!new_map)
			return (0);
		i = 0;
		while (i < cub->map_height)
		{
			new_map[i] = cub->map[i];
			i++;
		}
		new_map[i] = NULL;
		free(cub->map);
		cub->map = new_map;
		*capacity *= 2;
	}
	cub->map[cub->map_height] = line;
	cub->map_height++;
	cub->map[cub->map_height] = NULL;
	if ((int)ft_strlen(line) > cub->map_width)
		cub->map_width = ft_strlen(line);
	return (1);
}

static int	line_starts_with(char *line, const char *id)

{
	int	id_len;

	id_len = ft_strlen((char *)id);
	if (ft_strncmp(line, id, id_len) != 0)
		return (0);
	return (is_space_char(line[id_len]));
}

static int	parse_texture_line(char **slot, char *trimmed, const char *id)

{
	char	*value;
	int		idx;
	int		start;
	int		end;
	int		id_len;

	if (!line_starts_with(trimmed, id))
		return (0);
	if (*slot)
		return (ft_printf("Error\nDuplicate config identifier: %s\n", id), -1);
	id_len = ft_strlen((char *)id);
	idx = id_len;
	while (trimmed[idx] && is_space_char(trimmed[idx]))
		idx++;
	if (trimmed[idx] == '\0')
		return (ft_printf("Error\nMissing texture path for %s\n", id), -1);
	start = idx;
	while (trimmed[idx] && !is_space_char(trimmed[idx]))
		idx++;
	end = idx;
	while (trimmed[idx] && is_space_char(trimmed[idx]))
		idx++;
	if (trimmed[idx] != '\0')
		return (ft_printf("Error\nUnexpected tokens after texture path for %s\n", id), -1);
	value = ft_substr(trimmed, start, end - start);
	if (!value)
		return (ft_printf("Error\nMemory allocation failed while parsing texture %s\n", id), -1);
	if (value[0] == '\0')
		return (free(value), ft_printf("Error\nMissing texture path for %s\n", id), -1);
	*slot = value;
	return (1);
}

static int	parse_color_line(int *slot, char *trimmed, const char *id)

{
	int	idx;
	int	color;
	int	id_len;

	if (!line_starts_with(trimmed, id))
		return (0);
	if (*slot != -1)
		return (ft_printf("Error\nDuplicate config identifier: %s\n", id), -1);
	id_len = ft_strlen((char *)id);
	idx = id_len;
	while (trimmed[idx] && is_space_char(trimmed[idx]))
		idx++;
	if (trimmed[idx] == '\0')
		return (ft_printf("Error\nMissing RGB value for %s\n", id), -1);
	color = parse_rgb(trimmed + idx);
	if (color == -1)
		return (ft_printf("Error\nInvalid RGB format for %s (expected R,G,B in 0-255)\n", id), -1);
	*slot = color;
	return (1);
}

// Parsea una línea de configuración: 1 si OK, 0 si no es config, -1 si error
static int	parse_config_line(t_cub *cub, char *line)


{
	char	*trimmed;
	int		status;

	trimmed = ft_strtrim(line, " \t\r\n");
	if (!trimmed)
		return (ft_printf("Error\nMemory allocation failed while parsing configuration line\n"), -1);
	if (trimmed[0] == '\0')
		return (free(trimmed), 0);
	status = parse_texture_line(&cub->no_texture, trimmed, "NO");
	if (status != 0)
		return (free(trimmed), status);
	status = parse_texture_line(&cub->so_texture, trimmed, "SO");
	if (status != 0)
		return (free(trimmed), status);
	status = parse_texture_line(&cub->we_texture, trimmed, "WE");
	if (status != 0)
		return (free(trimmed), status);
	status = parse_texture_line(&cub->ea_texture, trimmed, "EA");
	if (status != 0)
		return (free(trimmed), status);
	status = parse_color_line(&cub->floor_color, trimmed, "F");
	if (status != 0)
		return (free(trimmed), status);
	status = parse_color_line(&cub->ceiling_color, trimmed, "C");
	if (status != 0)
		return (free(trimmed), status);
	return (free(trimmed), 0);
}

static int	is_config_complete(t_cub *cub)


{
	return (cub->no_texture && cub->so_texture && cub->we_texture
		&& cub->ea_texture && cub->floor_color != -1 && cub->ceiling_color != -1);
}

static int	handle_map_line(t_cub *cub, char *line, int *map_capacity)


{
	if (!is_map_line(line))
		return (ft_printf("Error\nInvalid map row (allowed chars: 0,1,N,S,E,W,space)\n"), 0);
	if (!append_map_line(cub, line, map_capacity))
		return (ft_printf("Error\nMemory allocation failed while storing map rows\n"), 0);
	return (1);
}

static int	parse_file_content(t_cub *cub, int fd)


{
	char	*line;
	int		map_started;
	int		config_status;
	int		map_capacity;

	map_started = 0;
	map_capacity = 0;
	line = get_next_line(fd);
	while (line)
	{
		strip_trailing_newline(line);
		if (!map_started)
		{
			if (is_blank_line(line))
			{
				free(line);
				line = get_next_line(fd);
				continue ;
			}
			config_status = parse_config_line(cub, line);
			if (config_status == -1)
				return (free(line), 0);
			if (config_status == 1)
			{
				free(line);
				line = get_next_line(fd);
				continue ;
			}
			if (!is_config_complete(cub))
			{
				if (is_map_line(line))
					return (free(line), ft_printf("Error\nMap found before full configuration (NO,SO,WE,EA,F,C)\n"), 0);
				return (free(line), ft_printf("Error\nUnknown configuration line before map\n"), 0);
			}
			if (!is_map_line(line))
				return (free(line), ft_printf("Error\nNon-map content found after configuration block\n"), 0);
			map_started = 1;
		}
		if (!handle_map_line(cub, line, &map_capacity))
			return (free(line), 0);
		line = get_next_line(fd);
	}
	if (!is_config_complete(cub))
		return (ft_printf("Error\nMissing required configuration keys (NO,SO,WE,EA,F,C)\n"), 0);
	if (!cub->map || cub->map_height == 0)
		return (ft_printf("Error\nMap block is missing after configuration\n"), 0);
	return (1);
}

// Consume el resto del archivo para vaciar el estado interno de get_next_line
static void	drain_remaining_lines(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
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
					return (ft_printf("Error\nMultiple player spawns found (expected exactly one N/S/E/W)\n"), 0);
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
		return (ft_printf("Error\nPlayer spawn missing (expected one of N/S/E/W)\n"), 0);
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

	// Verificar extensión .cub
	if (!is_valid_cub_filename(filename))
		return (ft_printf("Error\nInvalid map filename (expected non-hidden '*.cub', e.g. a.cub)\n"), 0);
	
	// Inicializar campos
	cub->floor_color = -1;
	cub->ceiling_color = -1;
	cub->map_width = 0;
	cub->map_height = 0;

	// Parsear archivo en una pasada: configuración y luego bloque de mapa
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_printf("Error\nCannot open map file: %s\n", filename), 0);
	if (!parse_file_content(cub, fd))
	{
		drain_remaining_lines(fd);
		return (close(fd), 0);
	}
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
