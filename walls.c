/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 18:27:43 by acharvoz          #+#    #+#             */
/*   Updated: 2025/09/13 01:26:54 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//fonction de dessin des murs, faire appel aux textures
//hit_side = nord ou sud ->ajouter ouest et est
//wall_color = texture ->fonction pour assigner





//start dans game_loop (minimap_utils)
//tout le raycasting dans draw_fov
//cub->map[i][j]

void	draw_ceiling_floor(t_cub *cub)
{
	int	x;
	int	y;

	y = 0;
	while (y < cub->window_height)
	{
		x = 0;
		// printf("%dwidth\n", cub->window_width);//-> 1860
		// printf("%dheight\n", cub->window_height);//-> 600
		while (x < cub->window_width)
		{
			if (y < cub->window_height / 2)
				put_pixel_to_image(cub, x, y, 0x0090ff);
			else
				put_pixel_to_image(cub, x, y, 0x006600);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(cub->mlx_ptr, cub->win_ptr, cub->minimap_img, 0, 0);
}

void	draw_wall_column(t_cub *cub, int col)
{
	int	wall_height;
	int	wall_start;
	int	wall_end;

	wall_height = (int)(cub->window_height / cub->wall_distance * TILE_SIZE);
	wall_start = (cub->window_height - wall_height) / 2;
	wall_end = wall_start + wall_height;
	if (wall_start < 0)
		wall_start = 0;
	if (wall_end >= cub->window_height)
		wall_end = cub->window_height - 1;
	draw_wall_texture(cub, wall_end, wall_start, col);
}

void	draw_wall_texture(t_cub *cub, int wall_end, int wall_start, int col)
{
	int	i;
	int	tex_x;
	int	tex_y;
	int	color;
	double wall_hit_x;

	if (cub->hit_side == 0)
		wall_hit_x = cub->player_y + cub->wall_distance * cub->ray_dir_y;
	else
		wall_hit_x = cub->player_x + cub->wall_distance * cub->ray_dir_x;
	wall_hit_x = wall_hit_x / TILE_SIZE;
	wall_hit_x = wall_hit_x - floor(wall_hit_x);
	tex_x = (int)(wall_hit_x * TEXT_SIZE);
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= TEXT_SIZE)
		tex_x = TEXT_SIZE - 1;
	i = wall_start;
	while(i <= wall_end)
	{
		tex_y = ((i - wall_start) * TEXT_SIZE) / (wall_end - wall_start + 1);
		if (tex_y < 0) 
			tex_y = 0;
		if (tex_y >= TEXT_SIZE) 
			tex_y = TEXT_SIZE - 1;
		color = get_texture_pixel(cub, tex_x, tex_y);
		put_pixel_to_image(cub, col, i, color);
		i++;
	}
}

void	init_one_texture(t_cub *cub)
{
	int tmp;
	
	tmp= TEXT_SIZE;
	cub->img_texture_north = mlx_xpm_file_to_image(cub->mlx_ptr, 
		"./textures/north.xpm", &tmp, &tmp);
	if (!cub->img_texture_north)
	{
		printf("Erreur: impossible de charger %s\n", cub->texture_north);
		exit(1);
	}
	printf("Texture chargée: %dx%d\n", tmp, tmp);
}

int	get_texture_pixel(t_cub *cub, int tex_x, int tex_y)
{
	char	*texture_data;
	char	*pixel;
	int		bpp, line_len, endian;
	int		color;

	texture_data = mlx_get_data_addr(cub->img_texture_north, &bpp, &line_len, &endian);
	if (tex_x < 0 || tex_x >= TEXT_SIZE || tex_y < 0 || tex_y >= TEXT_SIZE)
		return (0xFF0000);//print en rouge si error
	pixel = texture_data + (tex_y * line_len + tex_x * (bpp / 8));
	color = *(int*)pixel;//set ce que envoie
	return (color);
}

//creer image au debut du programme
//faire parsing le path existe

void	init_textures(t_cub *cub)
{
	int	trash;

	trash = TEXT_SIZE;
	cub->texture_north = mlx_xpm_file_to_image(cub->mlx_ptr, "./textures/north.xpm", &trash, &trash);
	cub->texture_south = mlx_xpm_file_to_image(cub->mlx_ptr, "./textures/south.xpm", &trash, &trash);
	cub->texture_west = mlx_xpm_file_to_image(cub->mlx_ptr, "./textures/west.xpm", &trash, &trash);
	cub->texture_east = mlx_xpm_file_to_image(cub->mlx_ptr, "./textures/south.xpm", &trash, &trash);
	if (!cub->texture_north || !cub->texture_south || !cub->texture_west || !cub->texture_east)
	{
		printf("aled\n");
		exit(1);
	}
}
