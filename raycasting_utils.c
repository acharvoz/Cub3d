/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 08:50:16 by acharvoz          #+#    #+#             */
/*   Updated: 2025/09/13 09:14:13 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//affiche le fov et appel en fonction du mode
//2d et 3d

void	show_fov(t_cub *cub, double ray_angle, int col)
{
	cub->ray_angle = ray_angle;
	cub->ray_dir_x = sin(cub->ray_angle);
	cub->ray_dir_y = cos(cub->ray_angle);
	ray_maths(cub);
	if (D2MODE)
		draw_dda_ray(cub);
	else
		draw_wall_column(cub, col);
}

//calcul le rayon et la largeur de mon "cone de fov"

void	draw_fov(t_cub *cub)
{
	int		i;
	double	camera_x;
	double	ray_dir_x;
	double	ray_dir_y;

	i = 0;
	while (i < cub->window_width)
	{
		camera_x = 2 * i / (double)cub->window_width - 1;
		ray_dir_x = cub->dir_x + cub->plane_x * camera_x;
		ray_dir_y = cub->dir_y + cub->plane_y * camera_x;
		cub->ray_pos_x = cub->player_x;
		cub->ray_pos_y = cub->player_y;
		cub->ray_dir_x = ray_dir_x;
		cub->ray_dir_y = ray_dir_y;
		ray_maths(cub);
		if (D2MODE)
			draw_dda_ray(cub);
		else
			draw_wall_column(cub, i);
		i++;
	}
}
