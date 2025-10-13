/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 21:47:56 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 19:04:15 by acharvoz         ###   ########.fr       */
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

# define WINDOW_WIDTH 1920
# define WINDOW_HEIGHT 1920
# define TILE_SIZE 60		// Chaque case = 10x10 pixels
# define PLAYER_SIZE_MINIMAP 45 // Taille du player dans la minimap

# define PI 3.141592653589793

# define D2MODE 0 //2d ou 3d

# define RAY_DEPTH 8

# define FOV 1.5 //doit etre litteral (peut pas PI/2 donc 1.5 = PI/2)
// == 90 //1 PI = 180 2 PI = 360 max pi min aucun

# define MOVE_SPEED 5
# define ROTATE_SPEED 0.05

# define TEXT_SIZE 480 //texture size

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
	double		player_x;	// position en pixels
	double		player_y;	// position en pixels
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
	char		*texture_north;
	char		*texture_south;
	char		*texture_west;
	char		*texture_east;
	int			floor_color[3];
	int			ceiling_color[3];
	int			map_start_index;

	double		center_ray_dir_x;
	double		center_ray_dir_y;
	double		center_ray_angle;

	double		center_point_x;		//centre du joueur
	double		center_point_y;
	double		plane_x;			//vecteur du plan de la cam (FOV)
	double		plane_y;
	double		dir_x;				// vecteur directionnels du joueur
	double		dir_y;
	double		move_speed;
	double		rot_speed;

	// Images MLX chargées (à ajouter dans votre structure)
	void		*img_texture_north;
	void		*img_texture_south;
	void		*img_texture_west;
	void		*img_texture_east;

	int			wall_start;
	char		*pixel;
	int			color;

	int			start_x;
	int			start_y;
}				t_cub;

//Parsing / init / utils
int		init_mlx(t_cub *cub);
void	*create_window(t_cub *cub);
int		parsing_start(int argc, char **argv, t_cub *cub);
void	parse_map(t_cub *cub);
void	fill_copy(t_cub *cub);
int		is_player(char c);
char	**get_file(char *filename, t_cub *cub);
void	cub_filename_error(void *map, t_cub *cub);
int		is_cub_file(char *filename);
void	parse_textures_and_colors(t_cub *cub, char *content);
void	parse_color(char *color_str, int *color_array, t_cub *cub);
void	create_map_copy(t_cub *cub);
void	error_exit(t_cub *cub, char *msg);
void	init_struct(t_cub *cub);
int		player_movements(t_cub *cub);
int		esc_keypress(t_cub *cub);
int		close_event(t_cub *cub);
int		is_valid_char(char c);
void	find_max_len(t_cub	*cub);
void	level_all_lines(t_cub	*cub, char **map);
void	realloc_lines(t_cub *cub, char **map);
char	**map_only_copy(char **file, int start, t_cub *cub);
void	floodfill(t_cub *cub, int x, int y);
int		get_map_height(t_cub *cub);
int		ft_intstrlen(char *str);
int		is_config_line(char *line);
int		check_all_elements(t_cub *cub);
int		init_minimap(t_cub *cub);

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
void	draw_map_tiles(t_cub *cub);
void	draw_square(t_cub *cub, int x, int y, int color);
void	clear_minimap_image(t_cub *cub);
int		calculate_minimap_size(t_cub *cub);
void	draw_square_player(t_cub *cub, int color);
void	draw_grid(t_cub *cub);

bool	in_range(t_cub *cub, int y, int x);
int		x_index(int x);
int		y_index(int y);
void	rotate_right(t_cub *cub);
void	rotate_left(t_cub *cub);
void	step_and_side(t_cub *cub);
void	dda(t_cub *cub);
void	calculate_distance(t_cub *cub);
void	draw_dda_ray(t_cub *cub);
void	free_old_map(t_cub *cub);

void	ray_maths(t_cub *cub);
void	draw_fov(t_cub *cub);
void	show_fov(t_cub *cub, double ray_angle, int col);

void	draw_ceiling_floor(t_cub *cub);
void	draw_wall_column(t_cub *cub, int col);
int		check_collision(t_cub *cub, double new_x, double new_y);
void	calculate_center_point(t_cub *cub);
void	init_player(t_cub *cub);

void	rotate(t_cub *cub, double rot);
void	player_orientation(t_cub *cub);

void	init_textures(t_cub *cub);
void	draw_wall_column(t_cub *cub, int col);
int		get_texture_pixel(t_cub *cub, int tex_x, int tex_y);
void	draw_wall_texture(t_cub *cub, int wall_end, int wall_start, int col);
void	calculate_texture_params(t_cub *cub, int *tex_x, double *step,
			double *tex_pos);
void	*get_wall_texture(t_cub *cub);

void	cleanup_resources(t_cub *cub);
void	init_struct2(t_cub *cub);
void	init_struct3(t_cub *cub);

int		check_caracs(t_cub *cub);
void	set_color(t_cub *cub, int *color_array, char *line, int *cfg);
void	set_texture(t_cub *cub, char **dest, char *line, int *cfg);
char	*read_file_content(int fd, t_cub *cub);
int		rgb_to_int(int *rgb);

#endif