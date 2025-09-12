/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 03:06:50 by acharvoz          #+#    #+#             */
/*   Updated: 2025/09/09 01:44:10 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

//px et py sont la position dans le carre pour le grand pixel

void	draw_square(t_cub *cub, int x, int y, int color)
{
	int	i;
	int	j;

	i = 0;
	while (i < TILE_SIZE)
	{
		j = 0;
		while (j < TILE_SIZE)
		{
			put_pixel_to_image(cub, x + j, y + i, color);
			j++;
		}
		i++;
	}
}

void	draw_square_player(t_cub *cub, int color)
{
	int	i;
	int	j;
	int	start_x;
	int	start_y;
	int	px;
	int	py;

	start_x = cub->player_x - PLAYER_SIZE_MINIMAP / 2;
	start_y = cub->player_y - PLAYER_SIZE_MINIMAP / 2;
	i = 0;
	while (i < PLAYER_SIZE_MINIMAP)
	{
		j = 0;
		while (j < PLAYER_SIZE_MINIMAP)
		{
			px = start_x + j;
			py = start_y + i;
			if (px >= 0 && px < cub->minimap_width && py >= 0 && py < cub->minimap_height)
				put_pixel_to_image(cub, px, py, color);
			j++;
		}
		i++;
	}
}

void	draw_map_tiles(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (i < cub->map_height)
	{
		j = 0;
		while (j < cub->map_width)
		{
			if (cub->map[i][j] == '1')
				draw_square(cub, j * TILE_SIZE, i * TILE_SIZE, 0xff8000);
			else if (cub->map[i][j] == '0' || cub->map[i][j] == ' '
					|| is_player(cub->map[i][j]))
				draw_square(cub, j * TILE_SIZE, i * TILE_SIZE, 0x000000);
			j++;
		}
		i++;
	}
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
