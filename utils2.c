/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 17:12:17 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/25 20:54:51 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	in_map_range(t_cub *cub, int y, int x)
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
