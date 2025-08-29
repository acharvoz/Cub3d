/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 18:27:43 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/29 20:35:54 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//start dans render_game (minimap_utils)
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

//fonction de dessin des murs, faire appel aux textures

void	draw_wall_column(t_cub *cub, int col)
{
	int	wall_height;
	int	wall_start;
	int	wall_end;
	int	y;
	int	wall_color;

	// Calculer la hauteur du mur à l'écran
	// Plus la distance est grande, plus le mur est petit
	wall_height = (int)(cub->window_height / cub->wall_distance * TILE_SIZE);
	
	// Centrer le mur verticalement
	wall_start = (cub->window_height - wall_height) / 2;
	wall_end = wall_start + wall_height;
	
	// S'assurer que les limites restent dans la fenêtre
	if (wall_start < 0)
		wall_start = 0;
	if (wall_end >= cub->window_height)
		wall_end = cub->window_height - 1;
	
	// Choisir la couleur selon le côté du mur touché (pour l'effet d'ombrage)
	if (cub->hit_side == 0)
		wall_color = 0xe615b8; // Mur vertical - plus clair
	else
		wall_color = 0xc89014; // Mur horizontal - plus sombre
	
	// Dessiner la colonne de mur
	y = wall_start;
	while (y <= wall_end)
	{
		put_pixel_to_image(cub, col, y, wall_color);
		y++;
	}
}
