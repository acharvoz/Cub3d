/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 21:51:05 by acharvoz          #+#    #+#             */
/*   Updated: 2025/09/13 00:57:28 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//effectuer le parsing avant de combler la copie

int	main(int argc, char **argv)
{
	t_cub	cub;
	int	x = 0;
	int	y = 0;

	init_struct(&cub);
	parsing_start(argc, argv, &cub);
	if (init_mlx(&cub) != 0)
		error_exit("MLX initialization failed\n");
	init_textures(&cub);
	init_one_texture(&cub);
	if (!create_window(&cub))
		error_exit("Window creation failed\n");
	if (init_minimap(&cub) != 0)
		error_exit("Minimap initialization failed\n");
	while(cub.map[x])
	{
		y = 0;
		while(cub.map[x][y])
		{
			printf("%c", cub.map[x][y]);
			y++;
		}
		printf("\n");
		x++;
	}
	mlx_loop_hook(cub.mlx_ptr, game_loop, &cub);
	mlx_hook(cub.win_ptr, 2, 1L << 0, key_press, &cub);
	mlx_hook(cub.win_ptr, 3, 1L << 1, key_release, &cub);
	mlx_hook(cub.win_ptr, 17, 0L, close_event, &cub);
	mlx_loop(cub.mlx_ptr);
	return (0);
}

void	init_struct(t_cub *cub)
{
	cub->map = NULL;
	cub->map_cpy = NULL;
	cub->mlx_ptr = NULL;
	cub->win_ptr = NULL;
	cub->minimap_img = NULL;
	cub->minimap_data = NULL;
	cub->minimap_bpp = 0;
	cub->minimap_line_len = 0;
	cub->minimap_endian = 0;
	cub->minimap_width = 0;
	cub->minimap_height = 0;
	cub->player_x = -1;
	cub->player_y = -1;
	cub->dir_x = 0;
	cub->dir_y = 1;
	cub->plane_x = 0;
	cub->plane_y = 0;
	cub->move_speed = MOVE_SPEED;
	cub->rot_speed = 0.05;
	cub->ray_angle = 0;
	cub->ray_dir_x = 0;
	cub->ray_dir_y = 0;
	cub->map_x = 0;
	cub->map_y = 0;
	cub->delta_x = 0;
	cub->delta_y = 0;
	cub->side_x = 0;
	cub->side_y = 0;
	cub->step_x = 0;
	cub->step_y = 0;
	cub->wall_distance = 0;
	cub->hit_side = 0;
	cub->move_forward = 0;
	cub->move_backward = 0;
	cub->move_right = 0;
	cub->move_left = 0;
	cub->rotate_left = 0;
	cub->rotate_right = 0;
	cub->texture_north = NULL;
	cub->texture_south = NULL;
	cub->texture_west = NULL;
	cub->texture_east = NULL;
	cub->floor_color[0] = -1;
	cub->floor_color[1] = -1;
	cub->floor_color[2] = -1;
	cub->ceiling_color[0] = -1;
	cub->ceiling_color[1] = -1;
	cub->ceiling_color[2] = -1;
	cub->map_start_index = 0;
	cub->center_ray_dir_x = 0;
	cub->center_ray_dir_y = 0;
	cub->center_ray_angle = 0;
	cub->center_point_x = 0;
	cub->center_point_y = 0;
	cub->player_angle = 0;
	// init_textures(cub);
	init_player(cub);
}
