/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:23:25 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/25 21:06:02 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//x = ligne donc player_x y = colonne donc player_y
//ray_x/y pour avancer sur le rayon puis converti en int(pour check les murs)
//step = endroit ou on check sur le rayon


//2PI = 360degres donc + ou - pour tourner 1 sens ou dans l'autre
//modifier pour bouger les bordures du FOV

void	rotate_right(t_cub *cub)
{
	cub->player_angle += 0.01;
	if (cub->player_angle >= 2 * PI)
		cub->player_angle -= 2 * PI;
}

void	rotate_left(t_cub *cub)
{
	cub->player_angle -= 0.01;
	if (cub->player_angle < 0)
		cub->player_angle += 2 * PI;
}

//fabs = valeur absolue de double/float abs = int;

// void	init_raycasting(t_cub *cub)
// {
	
// }

// void	raycasting(t_cub *cub)
// {
// 	int	i;

// 	i = 0;
// 	while(i < WINDOW_WIDTH)
// 	{
// 		//calcul l'angle du rayon de cette colonne
// 		cub->ray_angle = cub->player_angle - (FOV/2) + (i * FOV/WINDOW_WIDTH);
// 		cub->ray_dir_x = cos(cub->ray_angle);
// 		cub->ray_dir_y = sin(cub->ray_angle);
// 		cub->map_x = cub->player_x / TILE_SIZE;
// 		cub->map_y = cub->player_y / TILE_SIZE;
// 		dda_raycasting(cub);//lancer le dda avec l'angle de ce rayon
// 		draw_walls(cub);//dessiner la colonne i
// 		i++;
// 	}
// }

//x horizontal y vertical

// void	dda_raycasting(t_cub *cub)
// {
// 	if (cub->ray_dir_x == 0)
// 		cub->delta_x = 999999.0;
// 	else
// 		cub->delta_x = fabs(1.0 / cub->ray_dir_x);
// 	if (cub->ray_dir_y == 0)
// 		cub->delta_y = 999999.0;
// 	else
// 		cub->delta_y = fabs(1.0 / cub->ray_dir_y);
// 	step_and_side(cub);
// 	dda(cub);
// 	calculate_distance(cub);
// }

//calcul distance et direction de la prochaine intersection a partir de nous
//donc du player au debut puis de chaque "ligne"

// void	step_and_side(t_cub *cub)
// {
// 	if (cub->ray_dir_x < 0)
// 	{
// 		cub->step_x = -1;
// 		cub->side_x = (cub->player_x / TILE_SIZE - cub->map_x) * cub->delta_x;
// 	}
// 	else
// 	{
// 		cub->step_x = 1;
// 		cub->side_x = (cub->map_x + 1.0 - cub->player_x
// 				/ TILE_SIZE) * cub->delta_x;
// 	}
// 	if (cub->ray_dir_y < 0)
// 	{
// 		cub->step_y = -1;
// 		cub->side_y = (cub->player_y / TILE_SIZE - cub->map_y) * cub->delta_y;
// 	}
// 	else
// 	{
// 		cub->step_y = 1;
// 		cub->side_y = (cub->map_y + 1.0 - cub->player_y
// 				/ TILE_SIZE) * cub->delta_y;
// 	}
// }

// void	dda(t_cub *cub)
// {
// 	int	hit;
// 	int steps;

// 	hit = 0;
// 	steps = 0;
// 	while(steps < RAY_DEPTH && hit == 0)
// 	{
// 		if (cub->side_x < cub->side_y)
// 		{
// 			cub->side_x += cub->delta_x;
// 			cub->map_x += cub->step_x;
// 			cub->hit_side = 0;//Mur Nord/Sud
// 		}
// 		else
// 		{
// 			cub->side_y += cub->delta_y;
// 			cub->map_y += cub->step_y;
// 			cub->hit_side = 1;// Mur Est/Ouest
// 		}
// 		//Verifier si on a touche un mur
// 		printf("%d\n", cub->map_y);
// 		printf("%d\n", cub->map_x);
// 		if (in_map_range(cub, cub->map_y, cub->map_x) && cub->map_cpy[cub->map_y][cub->map_x] == '1')
// 			hit = 1;
// 		steps++;
// 	}
// }

// void	calculate_distance(t_cub *cub)
// {
// 	if (cub->hit_side == 0)// Mur Nord/Sud (vertical)
// 		cub->wall_distance = (cub->map_x - cub->player_x / TILE_SIZE
// 				+ (1 - cub->step_x) / 2) / cub->ray_dir_x;
// 	else// Mur Est/Ouest (horizontal)
// 		cub->wall_distance = (cub->map_y - cub->player_y / TILE_SIZE
// 				+ (1 - cub->step_y) / 2) / cub->ray_dir_y;
// 	// Correction de l'effet fisheye (bord des murs arrondis et plus petit)
// 	printf("wall_distance: %f\n", cub->wall_distance);
// 	cub->wall_distance *= cos(cub->ray_angle - cub->player_angle);
// 	draw_dda_ray(cub);
// }

// void	draw_walls(t_cub *cub)
// {
// 	(void)	cub;
// 	int wall_height;
	
// 	// Plus le mur est proche, plus il est haut
// 	wall_height = (int)(WINDOW_HEIGHT / cub->wall_distance);
// 	printf("Distance: %f\n", cub->wall_distance);

// 	// Dessiner une ligne verticale de cette hauteur
// 	// au centre de l'écran (sol + mur + plafond)
// }

// //dessine rayon dde mon player au wall

// void draw_dda_ray(t_cub *cub)
// {
// 	printf("wall_distance: %f\n", cub->wall_distance);// = 8 sauf quand je bouge les fleches
// 	int	current_x = cub->player_x;
// 	int	current_y = cub->player_y;
// 	int	distance = 0;

// 	while (distance < cub->wall_distance)
// 	{
// 		put_pixel_to_image(cub, current_x, current_y, 0x39FF14);
// 		current_x += cub->ray_dir_x;
// 		current_y += cub->ray_dir_y;
// 		distance += 1.0;
// 	}
// 	printf("Sorti de la boucle, distance finale: %d\n", distance);
// }
