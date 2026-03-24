#ifndef CUB3D_H
# define CUB3D_H

# include "../MLX42/include/MLX42/MLX42.h"
# include "../libft/libft.h"
# include <math.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>

# define WIDTH 1280
# define HEIGHT 720

//Estructura para el algoritmo DDA
//Esta estructura guarda los cálculos temporales de cada rayo (columna de píxeles)

typedef struct s_ray
{
	double	ra_dir_x;     // Dirección X del rayo (vector)
	double	ra_dir_y;     // Dirección Y del rayo (vector)
	int		map_x;        // Cuadrícula X actual del mapa donde está el rayo
	int		map_y;        // Cuadrícula Y actual del mapa donde está el rayo
	double	side_dist_x;  // Distancia del rayo desde su origen al primer lado X
	double	side_dist_y;  // Distancia del rayo desde su origen al primer lado Y
	double	delta_dist_x; // Distancia que recorre el rayo de una línea X a la siguiente
	double	delta_dist_y; // Distancia que recorre el rayo de una línea Y a la siguiente
	int		step_x;       // Dirección del salto en X (1 o -1)
	int		step_y;       // Dirección del salto en Y (1 o -1)
	int		side;         // ¿Chocó con un muro N/S (0) o E/O (1)?
	double	perp_dist;    // Distancia perpendicular (evita el efecto ojo de pez)
	int		line_h;       // Altura de la línea del muro que pintaremos en pantalla
	int		draw_start;   // Píxel donde empezamos a pintar la línea (Y)
	int		draw_end;     // Píxel donde terminamos de pintar la línea (Y)
	double	wall_x;		  //punto donde choca el rayo
	int		tex_x;		  //coordenada x de la textura
	int		tex_y;		  //coordenada y de la textura
	int		tex;
}	t_ray;

//Estructura principal del proyecto
//Contiene los punteros de MLX42 y el estado global del jugador/mundo

typedef struct s_cub
{
	mlx_t		*mlx;     // Puntero al contexto de MLX42
	mlx_image_t	*img;     // El "canvas" donde dibujamos cada frame
	double		pos_x;    // Posición X del jugador en el mapa
	double		pos_y;    // Posición Y del jugador en el mapa
	double		dir_x;    // Vector de dirección X (hacia dónde mira)
	double		dir_y;    // Vector de dirección Y (hacia dónde mira)
	double		plane_x;  // Vector X del plano de la cámara (FOV)
	double		plane_y;  // Vector Y del plano de la cámara (FOV)
	char		**map;    // Mapa dinámico parseado del archivo .cub
	int			map_width;    // Ancho del mapa
	int			map_height;   // Alto del mapa
	char		*no_texture;  // Ruta textura norte
	char		*so_texture;  // Ruta textura sur
	char		*we_texture;  // Ruta textura oeste
	char		*ea_texture;  // Ruta textura este
	int			floor_color;  // Color suelo RGB
	int			ceiling_color;// Color techo RGB
	mlx_texture_t	*textures[4];//las 4 direcciones
}	t_cub;

//funciones

void		calculate_line(t_ray *ray, t_cub *cub);
void		draw_walls(t_cub *cub);
void		key_hook(void *param);
void		draw_background(t_cub *cub);
uint32_t	get_pixel_color(mlx_texture_t *tex, uint32_t x, uint32_t y);

// Parser
int			parse_cub_file(t_cub *cub, char *filename);
void		free_cub_data(t_cub *cub);
int			parser_is_space_char(char c);
int			parser_is_blank_line(char *line);
void		parser_strip_trailing_newline(char *line);
int			parser_is_valid_cub_filename(const char *filename);
int			parser_parse_rgb(char *str);
int			parser_parse_config_line(t_cub *cub, char *line);
int			parser_is_config_complete(t_cub *cub);
int			parser_is_map_line(char *line);
int			parser_handle_map_line(t_cub *cub, char *line, int *map_capacity);
int			parser_parse_file_content(t_cub *cub, int fd);
void		parser_drain_remaining_lines(int fd);
int			parser_find_player(t_cub *cub);
void		parser_normalize_map_lines(t_cub *cub);

// Validations
int			validate_map(t_cub *cub);
int			validate_map_chars(t_cub *cub);
int			validate_map_borders(t_cub *cub);
int			validate_map_closed(t_cub *cub);


#endif