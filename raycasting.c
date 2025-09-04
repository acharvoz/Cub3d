/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:23:25 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/31 16:34:57 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//x = ligne donc player_x y = colonne donc player_y
//ray_x/y pour avancer sur le rayon puis converti en int(pour check les murs)
//step = endroit ou on check sur le rayon

//2PI = 360degres donc + ou - pour tourner 1 sens ou dans l'autre
//modifier pour bouger les bordures du FOV

void	init_player_angle(t_cub *cub)
{
	cub->player_angle = PI;  // 3.14159... (180 degrés)
	cub->center_ray_dir_x = sin(cub->player_angle);  // sin(PI) = 0
	cub->center_ray_dir_y = cos(cub->player_angle);  // cos(PI) = -1 (vers le bas)
}

void	rotate_left(t_cub *cub)
{
	cub->player_angle += 0.05;
	if (cub->player_angle >= 2 * PI)
		cub->player_angle -= 2 * PI;
	cub->center_ray_dir_x = sin(cub->player_angle);
	cub->center_ray_dir_y = cos(cub->player_angle);
}

void	rotate_right(t_cub *cub)
{
	cub->player_angle -= 0.05;
	if (cub->player_angle < 0)
		cub->player_angle += 2 * PI;
	cub->center_ray_dir_x = sin(cub->player_angle);
	cub->center_ray_dir_y = cos(cub->player_angle);
}

void	ray_maths(t_cub *cub)
{
	double	len;

	len = 1;
	if (len != 0)
	{
		cub->ray_dir_x /= len;
		cub->ray_dir_y /= len;
	}
	cub->ray_pos_x = cub->player_x;
	cub->ray_pos_y = cub->player_y;
	cub->map_x = (int)(cub->ray_pos_x / TILE_SIZE);
	cub->map_y = (int)(cub->ray_pos_y / TILE_SIZE);
	if (cub->ray_dir_x == 0)
		cub->delta_x = 999999.0;
	else
		cub->delta_x = fabs(1.0 / cub->ray_dir_x);
	if (cub->ray_dir_y == 0)
		cub->delta_y = 999999.0;
	else
		cub->delta_y = fabs(1.0 / cub->ray_dir_y);
	step_and_side(cub);
	dda(cub);
}

void	step_and_side(t_cub *cub)
{
	if (cub->ray_dir_x < 0)
	{
		cub->step_x = -1;
		cub->side_x = (cub->ray_pos_x / TILE_SIZE - cub->map_x) * cub->delta_x;
	}
	else
	{
		cub->step_x = 1;
		cub->side_x = (cub->map_x + 1.0 - cub->ray_pos_x / TILE_SIZE)
			* cub->delta_x;
	}
	if (cub->ray_dir_y < 0)
	{
		cub->step_y = -1;
		cub->side_y = (cub->ray_pos_y / TILE_SIZE - cub->map_y) * cub->delta_y;
	}
	else
	{
		cub->step_y = 1;
		cub->side_y = (cub->map_y + 1.0 - cub->ray_pos_y / TILE_SIZE)
			* cub->delta_y;
	}
}

void	dda(t_cub *cub)
{
	int	hit;

	hit = 0;
	while (hit == 0)
	{
		if (cub->side_x < cub->side_y)
		{
			cub->side_x += cub->delta_x;
			cub->map_x += cub->step_x;
			cub->hit_side = 0;
		}
		else
		{
			cub->side_y += cub->delta_y;
			cub->map_y += cub->step_y;
			cub->hit_side = 1;
		}
		if (cub->map[cub->map_y][cub->map_x] == '1')
			hit = 1;
	}
	calculate_distance(cub);
}

void	calculate_distance(t_cub *cub)
{
	if (cub->hit_side == 0)
		cub->wall_distance = (cub->map_x * TILE_SIZE - cub->ray_pos_x
				+ (1 - cub->step_x) * TILE_SIZE / 2) / cub->ray_dir_x;
	else
		cub->wall_distance = (cub->map_y * TILE_SIZE - cub->ray_pos_y
				+ (1 - cub->step_y) * TILE_SIZE / 2) / cub->ray_dir_y;
	cub->wall_distance = fabs(cub->wall_distance);
	// printf("DIST (pixels) = %f\n", cub->wall_distance);
	if (cub->wall_distance < 0)
		cub->wall_distance = 0;
}

void	draw_dda_ray(t_cub *cub)
{
	double	current_x;
	double	current_y;
	double	distance;

	current_x = cub->ray_pos_x;
	current_y = cub->ray_pos_y;
	distance = 0;
	
	while (distance < cub->wall_distance)
	{
		if (distance == cub->wall_distance / 2)
			calculate_center_point(cub);
		put_pixel_to_image(cub, (int)current_x, (int)current_y, 0x00FF00);
		current_x += cub->ray_dir_x;
		current_y += cub->ray_dir_y;
		distance += 1;
		if (cub->wall_distance >= WINDOW_WIDTH * 2)
		{
			printf("erreur raycasting\n");
			exit(0);
		}
	}
}

/*
	utiliser la boucle de draw_dda_ray pour afficher le fov
	afficher les rayons de tout le fov en 1 fois grace a l'affichage dans la memoire
*/

void	show_fov(t_cub *cub, double ray_angle, int col)
{
	cub->ray_angle = ray_angle;
	cub->ray_dir_x = sin(cub->ray_angle);
	cub->ray_dir_y = cos(cub->ray_angle);
	ray_maths(cub);
	if (D2MODE)
		draw_dda_ray(cub); // affichage en 2D
	else
		draw_wall_column(cub, col); // affichage en 3D
}

//calcul le rayon et la largeur de mon "cone de fov"

void	draw_fov(t_cub *cub)
{
	int		i;
	double	ray_angle;
	cub->center_ray_angle = cub->player_angle;
	cub->center_ray_dir_x = sin(cub->center_ray_angle);
	cub->center_ray_dir_y = cos(cub->center_ray_angle);
	i = 0;
	while (i < cub->window_width)
	{
		ray_angle = (cub->player_angle - FOV / 2)
			+ (i * FOV / cub->window_width);
		show_fov(cub, ray_angle, i);
		i++;
	}
}

/*
Résultat :

Chaque rayon correspond à une colonne de l'écran
La distance trouvée par chaque rayon déterminera la hauteur du mur à dessiner dans cette colonne
Plus le mur est proche, plus la colonne sera haute
Plus le mur est loin, plus la colonne sera petite

*/