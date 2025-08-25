/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 03:46:49 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/25 20:54:48 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//check les deux coins du sens de direction (forward alors les deux en haut)

int	move_forward(t_cub *cub)
{
	int	new_x;
	int	new_y;
	int	map_x;
	int	map_y;

	new_x = cub->player_x - 2;
	new_y = cub->player_y;
	map_x = x_index(new_x - PLAYER_SIZE_MINIMAP / 2);
	map_y = y_index(new_y - PLAYER_SIZE_MINIMAP / 2);
	if (!in_map_range(cub, map_x, map_y)
		|| cub->map_cpy[map_x][map_y] == '1')
		return (0);
	map_x = x_index(new_x - PLAYER_SIZE_MINIMAP / 2);
	map_y = y_index(new_y + PLAYER_SIZE_MINIMAP / 2);
	if (!in_map_range(cub, map_x, map_y)
		|| cub->map_cpy[map_x][map_y] == '1')
		return (0);
	cub->player_x = new_x;
	return (0);
}

int	move_backward(t_cub *cub)
{
	int	new_x;
	int	new_y;
	int	map_x;
	int	map_y;

	new_x = cub->player_x + 2;
	new_y = cub->player_y;
	map_x = x_index(new_x + PLAYER_SIZE_MINIMAP / 2);
	map_y = y_index(new_y - PLAYER_SIZE_MINIMAP / 2);
	if (!in_map_range(cub, map_x, map_y)
		|| cub->map_cpy[map_x][map_y] == '1')
		return (0);
	map_x = x_index(new_x + PLAYER_SIZE_MINIMAP / 2);
	map_y = y_index(new_y + PLAYER_SIZE_MINIMAP / 2);
	if (!in_map_range(cub, map_x, map_y)
		|| cub->map_cpy[map_x][map_y] == '1')
		return (0);
	cub->player_x = new_x;
	return (0);
}

int	move_left(t_cub *cub)
{
	int	new_x;
	int	new_y;
	int	map_x;
	int	map_y;

	new_x = cub->player_x;
	new_y = cub->player_y - 2;
	map_x = x_index(new_x - PLAYER_SIZE_MINIMAP / 2);
	map_y = y_index(new_y - PLAYER_SIZE_MINIMAP / 2);
	if (!in_map_range(cub, map_x, map_y)
		|| cub->map_cpy[map_x][map_y] == '1')
		return (0);
	map_x = x_index(new_x + PLAYER_SIZE_MINIMAP / 2);
	map_y = y_index(new_y - PLAYER_SIZE_MINIMAP / 2);
	if (!in_map_range(cub, map_x, map_y)
		|| cub->map_cpy[map_x][map_y] == '1')
		return (0);
	cub->player_y = new_y;
	return (0);
}

int	move_right(t_cub *cub)
{
	int	new_x;
	int	new_y;
	int	map_x;
	int	map_y;

	new_x = cub->player_x;
	new_y = cub->player_y + 2;
	map_x = x_index(new_x - PLAYER_SIZE_MINIMAP / 2);
	map_y = y_index(new_y + PLAYER_SIZE_MINIMAP / 2);
	if (!in_map_range(cub, map_x, map_y)
		|| cub->map_cpy[map_x][map_y] == '1')
		return (0);
	map_x = x_index(new_x + PLAYER_SIZE_MINIMAP / 2);
	map_y = y_index(new_y + PLAYER_SIZE_MINIMAP / 2);
	if (!in_map_range(cub, map_x, map_y)
		|| cub->map_cpy[map_x][map_y] == '1')
		return (0);
	cub->player_y = new_y;
	return (0);
}

int	esc_key(int keycode, t_cub *cub)
{
	if (keycode == ESC_KEY)
		esc_keypress(cub);
	return (0);
}
