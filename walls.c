/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 18:27:43 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 18:55:00 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//start dans game_loop (minimap_utils)
//tout le raycasting dans draw_fov
//cub->map[i][j]

int	rgb_to_int(int *rgb)
{
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}

void	draw_ceiling_floor(t_cub *cub)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < cub->window_height)
	{
		x = 0;
		while (x < cub->window_width)
		{
			if (y < cub->window_height / 2)
				color = rgb_to_int(cub->ceiling_color);
			else
				color = rgb_to_int(cub->floor_color);
			put_pixel_to_image(cub, x, y, color);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(cub->mlx_ptr, cub->win_ptr,
		cub->minimap_img, 0, 0);
}

// Calcule la hauteur du mur a l'ecran et ses limites de rendu
// utilise une distance minimale pour eviter les divs par zero (etend l'image)

void	draw_wall_column(t_cub *cub, int col)
{
	int		wall_height;
	int		wall_start;
	int		wall_end;
	double	safe_distance;

	safe_distance = cub->wall_distance;
	if (safe_distance < 0.1)
		safe_distance = 0.1;
	wall_height = (int)(cub->window_height / safe_distance * TILE_SIZE);
	wall_start = (cub->window_height - wall_height) / 2;
	wall_end = wall_start + wall_height;
	if (wall_start < 0)
		wall_start = 0;
	if (wall_end >= cub->window_height)
		wall_end = cub->window_height - 1;
	draw_wall_texture(cub, wall_end, wall_start, col);
}

// Calcule les parametres de texture : position X, pas d'incrementation Y
// utilise la vraie hauteur pour garder les bonnes proportions (etend l'image)
// inverse aussi tex_x pour afficher la texture north correctement

void	calculate_texture_params(t_cub *cub, int *tex_x, double *step,
		double *tex_pos)
{
	double	wall_hit_x;
	int		actual_wall_height;

	if (cub->hit_side == 0)
		wall_hit_x = cub->player_y + cub->wall_distance * cub->ray_dir_y;
	else
		wall_hit_x = cub->player_x + cub->wall_distance * cub->ray_dir_x;
	wall_hit_x = wall_hit_x / TILE_SIZE;
	wall_hit_x = wall_hit_x - floor(wall_hit_x);
	*tex_x = (int)(wall_hit_x * TEXT_SIZE);
	if ((cub->hit_side == 0 && cub->ray_dir_x < 0)
		|| (cub->hit_side == 1 && cub->ray_dir_y > 0))
		*tex_x = TEXT_SIZE - 1 - *tex_x;
	if (*tex_x < 0)
		*tex_x = 0;
	if (*tex_x >= TEXT_SIZE)
		*tex_x = TEXT_SIZE - 1;
	actual_wall_height = (int)(cub->window_height / cub->wall_distance
			* TILE_SIZE);
	*step = (double)TEXT_SIZE / actual_wall_height;
	*tex_pos = (cub->wall_start - (cub->window_height - actual_wall_height)
			/ 2) * (*step);
}

void	draw_wall_texture(t_cub *cub, int wall_end, int wall_start, int col)
{
	int		i;
	int		tex_x;
	int		color;
	double	step;
	double	tex_pos;

	cub->wall_start = wall_start;
	calculate_texture_params(cub, &tex_x, &step, &tex_pos);
	i = wall_start;
	while (i <= wall_end)
	{
		color = (int)tex_pos;
		if (color < 0)
			color = 0;
		if (color >= TEXT_SIZE)
			color = TEXT_SIZE - 1;
		color = get_texture_pixel(cub, tex_x, color);
		put_pixel_to_image(cub, col, i, color);
		tex_pos += step;
		i++;
	}
}

void	*get_wall_texture(t_cub *cub)
{
	if (cub->hit_side == 0)
	{
		if (cub->ray_dir_x > 0)
			return (cub->img_texture_west);
		else
			return (cub->img_texture_east);
	}
	else
	{
		if (cub->ray_dir_y > 0)
			return (cub->img_texture_north);
		else
			return (cub->img_texture_south);
	}
}
