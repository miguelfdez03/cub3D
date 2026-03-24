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

// Structure used by the DDA algorithm
// Stores temporary per-ray calculations (one screen column per ray)

typedef struct s_ray
{
	double	ra_dir_x;     
	double	ra_dir_y;     
	int		map_x;        
	int		map_y;        
	double	side_dist_x;  
	double	side_dist_y;  
	double	delta_dist_x; 
	double	delta_dist_y; 
	int		step_x;       
	int		step_y;       
	int		side;         
	double	perp_dist;    
	int		line_h;       
	int		draw_start;   
	int		draw_end;     
	double	wall_x;		  
	int		tex_x;		  
	int		tex_y;		  
	int		tex;
}	t_ray;

// Main project structure
// Holds MLX42 pointers and the global player/world state

typedef struct s_cub
{
	mlx_t		*mlx;     
	mlx_image_t	*img;     
	double		pos_x;    
	double		pos_y;    
	double		dir_x;    
	double		dir_y;    
	double		plane_x;  
	double		plane_y;  
	char		**map;    
	int			map_width;    
	int			map_height;   
	char		*no_texture;  
	char		*so_texture;  
	char		*we_texture;  
	char		*ea_texture;  
	int			floor_color;  
	int			ceiling_color;
	mlx_texture_t	*textures[4];
}	t_cub;

// Functions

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