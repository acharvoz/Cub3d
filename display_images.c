/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_images.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 16:55:35 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/25 21:06:39 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//init ce dont on a besoin pour afficher les images d'un coup

// int	init_game_buffer(t_cub *cub)
// {
// 	cub->game_img = mlx_new_image(cub->mlx_ptr,
// 			cub->window_width, cub->window_height);
// 	if (!cub->game_img)
// 		return (-1);
// 	cub->game_addr = mlx_get_data_addr(cub->game_img, &cub->game_bpp,
// 			&cub->game_line_len, &cub->game_endian);
// 	if (!cub->game_addr)
// 		return (-1);
// 	return (0);
// }

//imprime sol et plafond

// void	draw_ceiling_floor(t_cub *cub)
// {
// 	int	x;
// 	int	y;

// 	x = 0;
// 	while (x < cub->window_height / 2)
// 	{
// 		y = 0;
// 		while (y < cub->window_width)
// 			put_pixel_to_image_game(cub, y++, x, 0xADD8E6);
// 		x++;
// 	}
// 	while (x < cub->window_height)
// 	{
// 		y = 0;
// 		while (y < cub->window_width)
// 			put_pixel_to_image_game(cub, y++, x, 0x00AA00);
// 		x++;
// 	}
// }

//appel dans gameloop pour afficher les images (floor et ceiling atm)

// void	render_game_frame(t_cub *cub)
// {
// 	mlx_put_image_to_window(cub->mlx_ptr, cub->win_ptr, cub->game_img, 0, 0);
// }

// void	put_pixel_to_image_game(t_cub *cub, int x, int y, int color)
// {
// 	char	*dst;

// 	if (x < 0 || x >= cub->window_width)
// 		return ;
// 	if (y < 0 || y >= cub->window_height)
// 		return ;
// 	dst = cub->game_addr + (y * cub->game_line_len);
// 	dst += (x * (cub->game_bpp / 8));
// 	*(unsigned int *)dst = color;
// }
