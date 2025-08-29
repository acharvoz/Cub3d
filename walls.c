/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 18:27:43 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/29 18:35:10 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_ceiling_floor(t_cub *cub)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (x < WINDOW_HEIGHT)
	{
		while (y < WINDOW_WIDTH)
		{
			put_pixel_to_image(cub, y, x, 0x0090ff);
			y++;
		}
		x++;
	}
	mlx_put_image_to_window(cub->mlx_ptr, cub->win_ptr, cub->minimap_img, y, x);
}
