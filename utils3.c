/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 08:48:37 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 18:51:22 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//check si c'est un des carac du player

int	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

//2PI = 360degres donc + ou - pour tourner 1 sens ou dans l'autre
//modifier pour bouger les bordures du FOV

void	init_player(t_cub *cub)
{
	cub->player_x = 3 * TILE_SIZE;
	cub->player_y = 3 * TILE_SIZE;
}

void	rotate(t_cub *cub, double rot)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = cub->dir_x;
	old_plane_x = cub->plane_x;
	cub->dir_x = cub->dir_x * cos(rot) - cub->dir_y * sin(rot);
	cub->dir_y = old_dir_x * sin(rot) + cub->dir_y * cos(rot);
	cub->plane_x = cub->plane_x * cos(rot) - cub->plane_y * sin(rot);
	cub->plane_y = old_plane_x * sin(rot) + cub->plane_y * cos(rot);
}

void	rotate_left(t_cub *cub)
{
	rotate(cub, -ROTATE_SPEED);
}

void	rotate_right(t_cub *cub)
{
	rotate(cub, ROTATE_SPEED);
}
