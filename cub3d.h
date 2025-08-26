/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 21:47:56 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/26 21:38:55 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdio.h>
# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>
# include <limits.h>
# include <signal.h>
# include <pthread.h>
# include <stdbool.h>
# include <sys/time.h>
# include "../libft/libft.h"
# include "../get_next_line/get_next_line.h"
# include <readline/history.h>
# include <readline/readline.h>
# include "minilibx-linux/mlx.h"
# include <math.h>

# define ESC_KEY 	65307
# define W			119
# define A			97
# define S			115
# define D			100

# define Z			122
# define Q			113

# define ROTATE_LEFT		65361
# define ROTATE_RIGHT		65363

# define WINDOW_WIDTH 1280
# define WINDOW_HEIGHT 720
# define TILE_SIZE 60		// Chaque case = 10x10 pixels
# define PLAYER_SIZE_MINIMAP 45 // Taille du player dans la minimap

# define PI 3.141592653589793

# define D2MODE 1//test
# define RAY_DEPTH 8

# define FOV 60

typedef struct s_cub
{
	
	// Raycasting
	double		player_angle;
	double		ray_angle;
	double		ray_dir_x;
	double		ray_dir_y;
	int			map_x;
	int			map_y;
	double		delta_x;
	double		delta_y;
	double		side_x;
	double		side_y;
	int			step_x;
	int			step_y;
	double		wall_distance;
	int			hit_side;
	double		ray_pos_x;
	double		ray_pos_y;
	
	
	
	// Map
	char		**map;
	char		**map_cpy;
	int			map_width;
	int			map_height;
	int			player_x;	// position en pixels
	int			player_y;	// position en pixels
	char		player_orientation;


	// MLX
	void		*mlx_ptr;
	void		*win_ptr;
	
	// Minimap
	void		*minimap_img;
	char		*minimap_data;
	int			minimap_bpp;
	int			minimap_line_len;
	int			minimap_endian;
	int			minimap_width;
	int			minimap_height;
	

	//Largeur hauteur x y
	int			window_width;
	int			window_height;

	int			move_forward;
	int			move_backward;
	int			move_right;
	int			move_left;
	int			rotate_left;
	int			rotate_right;


	//Informations fichier .cub
	char	*texture_north;
	char	*texture_south;
	char	*texture_west;
	char	*texture_east;
	int		floor_color[3];
	int		ceiling_color[3];
	int		map_start_index;


	
}				t_cub;

// Prototypes

//Parsing / init / utils
int		init_mlx(t_cub *cub);
void	*create_window(t_cub *cub);
int		parsing_start(int argc, char **argv, t_cub *cub);
int		parse_map(t_cub *cub);
void	fill_copy(t_cub *cub);
int		is_player(char c);
char	**get_file(char *filename, t_cub *cub);
void	cub_filename_error(void *map);
int		is_cub_file(char *filename);
void	parse_textures_and_colors(t_cub *cub);
void	parse_color(char *color_str, int *color_array);
void	create_map_copy(t_cub *cub);
void	error_exit(char *msg);
void	init_struct(t_cub *cub);
int		player_movements(t_cub *cub);
int		esc_keypress(t_cub *cub);
int		close_event(t_cub *cub);
int		is_valid_char(char c);
void	find_max_len(t_cub	*cub);
void	level_all_lines(t_cub	*cub, char **map);
void	realloc_lines(t_cub *cub, char **map);
int		find_map_start(char **file);
char	**map_only_copy(char **file, int start);
void	floodfill(t_cub *cub, int x, int y);
int		get_map_height(t_cub *cub);
int		ft_intstrlen(char *str);
int		is_config_line(char *line);
int		check_all_elements(t_cub *cub);
int		init_minimap(t_cub *cub);
void	init_struct_2(t_cub *cub);

//Mlx hooks / utils
int		esc_key(int keycode, t_cub *cub);
int		move_forward(t_cub *cub);
int		move_left(t_cub *cub);
int		move_backward(t_cub *cub);
int		move_right(t_cub *cub);
int		game_loop(t_cub *cub);
int		key_press(int keycode, t_cub *cub);
int		key_release(int keycode, t_cub *cub);

//Drawing and rendering
void	put_pixel_to_image(t_cub *cub, int x, int y, int color);
void	render_minimap(t_cub *cub);
void	draw_map_tiles(t_cub *cub);
void	draw_square(t_cub *cub, int x, int y, int color);
void	clear_minimap_image(t_cub *cub);
int		calculate_minimap_size(t_cub *cub);
void	draw_square_player(t_cub *cub, int color);

bool	in_range(t_cub *cub, int y, int x);
int		x_index(int x);
int		y_index(int y);
void	draw_ray(t_cub *cub);
void	rotate_right(t_cub *cub);
void	rotate_left(t_cub *cub);
void	draw_ceiling_floor(t_cub *cub);
void	init_struct_3(t_cub *cub);
void	put_pixel_to_image_game(t_cub *cub, int x, int y, int color);
int		init_game_buffer(t_cub *cub);
void	render_game_frame(t_cub *cub);
void	init_raycasting(t_cub *cub);
void	raycasting(t_cub *cub);
void	dda_raycasting(t_cub *cub);
void	draw_walls(t_cub *cub);
void	step_and_side(t_cub *cub);
void	dda(t_cub *cub);
void	calculate_distance(t_cub *cub);
void	draw_dda_ray(t_cub *cub);
void	free_old_map(t_cub *cub);
void	draw_grid(t_cub *cub);
void	draw_simple_grid(t_cub *cub);

void	ray_maths(t_cub *cub);



#endif