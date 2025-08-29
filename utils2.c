/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 17:12:17 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/29 22:20:39 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	in_range(t_cub *cub, int y, int x)
{
	if (y >= 0 && y < cub->map_height && x >= 0 && x < cub->map_width)
		return (true);
	return (false);
}

int	x_index(int x)
{
	return ((x - (x % TILE_SIZE)) / TILE_SIZE);
}

int	y_index(int y)
{
	return ((y - (y % TILE_SIZE)) / TILE_SIZE);
}

int	esc_key(int keycode, t_cub *cub)
{
	if (keycode == ESC_KEY)
		esc_keypress(cub);
	return (0);
}


int	check_collision(t_cub *cub, double new_x, double new_y)
{
	int	map_x, map_y;
	int	half_size = PLAYER_SIZE_MINIMAP / 2;

	// Vérifier les 4 coins du joueur
	map_x = x_index(new_x - half_size);
	map_y = y_index(new_y - half_size);
	if (!in_range(cub, map_y, map_x) || cub->map_cpy[map_y][map_x] == '1')
		return (0);
	
	map_x = x_index(new_x + half_size);
	map_y = y_index(new_y - half_size);
	if (!in_range(cub, map_y, map_x) || cub->map_cpy[map_y][map_x] == '1')
		return (0);
	
	map_x = x_index(new_x - half_size);
	map_y = y_index(new_y + half_size);
	if (!in_range(cub, map_y, map_x) || cub->map_cpy[map_y][map_x] == '1')
		return (0);
	
	map_x = x_index(new_x + half_size);
	map_y = y_index(new_y + half_size);
	if (!in_range(cub, map_y, map_x) || cub->map_cpy[map_y][map_x] == '1')
		return (0);
	
	return (1);
}
