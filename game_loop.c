/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_loop.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 03:06:20 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/29 18:32:31 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	game_loop(t_cub *cub)
{
	player_movements(cub);
	render_minimap(cub);
	// draw_dda_ray(cub);
	// printf("player_angle = %f\n", cub->player_angle);
	// printf("player_x = %d\n", cub->player_x);
	return (0);
}

int	key_press(int keycode, t_cub *cub)
{
	if (keycode == ESC_KEY)
	{
		esc_keypress(cub);
		return (0);
	}
	if (keycode == W || keycode == Z)
		cub->move_forward = 1;
	if (keycode == A || keycode == Q)
		cub->move_left = 1;
	if (keycode == S)
		cub->move_backward = 1;
	if (keycode == D)
		cub->move_right = 1;
	if (keycode == ROTATE_RIGHT)
		cub->rotate_right = 1;
	if (keycode == ROTATE_LEFT)
		cub->rotate_left = 1;
	return (0);
}

int	key_release(int keycode, t_cub *cub)
{
	if (keycode == W || keycode == Z)
		cub->move_forward = 0;
	if (keycode == A || keycode == Q)
		cub->move_left = 0;
	if (keycode == S)
		cub->move_backward = 0;
	if (keycode == D)
		cub->move_right = 0;
	if (keycode == ROTATE_RIGHT)
		cub->rotate_right = 0;
	if (keycode == ROTATE_LEFT)
		cub->rotate_left = 0;
	return (0);
}

int	player_movements(t_cub *cub)
{
	if (cub->move_forward)
		move_forward(cub);
	if (cub->move_left)
		move_left(cub);
	if (cub->move_backward)
		move_backward(cub);
	if (cub->move_right)
		move_right(cub);
	if (cub->rotate_right)
		rotate_right(cub);
	if (cub->rotate_left)
		rotate_left(cub);
	return (0);
}

void	draw_grid(t_cub *cub)
{
	int	x;
	int	y;

	y = 0;
	while (y <= cub->map_height * TILE_SIZE)
	{
		x = -1;
		while (x++ <= cub->map_width * TILE_SIZE)
			put_pixel_to_image(cub, x, y, 0xFFFFFF);
		y += TILE_SIZE;
	}
	mlx_put_image_to_window(cub->mlx_ptr, cub->win_ptr, cub->minimap_img, x, y);
	x = 0;
	while (x <= cub->map_width * TILE_SIZE)
	{
		y = -1;
		while (y++ <= cub->map_height * TILE_SIZE)
			put_pixel_to_image(cub, x, y, 0xFFFFFF);
		x += TILE_SIZE;
	}
	mlx_put_image_to_window(cub->mlx_ptr, cub->win_ptr, cub->minimap_img, x, y);
}

/*
	|| keycode == ARROW_LEFT
	|| keycode == ARROW_RIGHT
	pour le deplacement de la camera
*/

