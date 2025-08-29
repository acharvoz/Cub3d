/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:23:25 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/29 17:46:30 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//x = ligne donc player_x y = colonne donc player_y
//ray_x/y pour avancer sur le rayon puis converti en int(pour check les murs)
//step = endroit ou on check sur le rayon

//2PI = 360degres donc + ou - pour tourner 1 sens ou dans l'autre
//modifier pour bouger les bordures du FOV

void	rotate_left(t_cub *cub)
{
	cub->player_angle += 0.005;
	if (cub->player_angle >= 2 * PI)
		cub->player_angle -= 2 * PI;
}

void	rotate_right(t_cub *cub)
{
	cub->player_angle -= 0.005;
	if (cub->player_angle < 0)
		cub->player_angle += 2 * PI;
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
	if (cub->wall_distance < 0)
		cub->wall_distance = 0;
	// printf("DIST (pixels) = %f\n", cub->wall_distance);
	draw_dda_ray(cub);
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

void show_fov(t_cub *cub, double ray_angle)
{
	// 1. Mettre à jour l'angle du rayon actuel
	cub->ray_angle = ray_angle;
	// 2. Recalculer ray_dir_x et ray_dir_y pour ce nouvel angle
	cub->ray_dir_x = sin(cub->ray_angle);
	cub->ray_dir_y = cos(cub->ray_angle);
	// 3. Relancer tout le processus DDA pour ce rayon
	ray_maths(cub);//refaire le process du seul rayon pour chaque rayon
	// 4. draw_dda_ray() sera appelé automatiquement par ray_maths()
}

//calcul le rayon et la largeur de mon "cone de fov"
//calcul aussi la wall distance et lance le dessin des murs en 3D

void draw_fov(t_cub *cub)
{
	int		i;
	double	ray_angle;
	i = 0;
	while (i < WINDOW_WIDTH)
	{
		ray_angle = (cub->player_angle - FOV/2) + (i * FOV / WINDOW_WIDTH);
		show_fov(cub, ray_angle);
		i++;// i = nbr de rayon en tout
	}
	mlx_put_image_to_window(cub->mlx_ptr, cub->win_ptr,
		cub->minimap_img, 0, 0);
}

/*
Résultat :

Chaque rayon correspond à une colonne de l'écran
La distance trouvée par chaque rayon déterminera la hauteur du mur à dessiner dans cette colonne
Plus le mur est proche, plus la colonne sera haute
Plus le mur est loin, plus la colonne sera petite

*/