/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 01:41:40 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 18:51:25 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

//Endian de l'image -> endian = ordre des octets

int	init_minimap(t_cub *cub)
{
	calculate_minimap_size(cub);
	if (cub->minimap_width <= 0 || cub->minimap_height <= 0)
	{
		printf("Error: minimap size is invalid (width=%d, height=%d)\n",
			cub->minimap_width, cub->minimap_height);
		return (-1);
	}
	cub->minimap_img = mlx_new_image(cub->mlx_ptr,
			cub->minimap_width, cub->minimap_height);
	if (!cub->minimap_img)
		return (-1);
	cub->minimap_data = mlx_get_data_addr(cub->minimap_img, &cub->minimap_bpp,
			&cub->minimap_line_len, &cub->minimap_endian);
	if (!cub->minimap_data)
		return (-1);
	return (0);
}

//taille affichage dans la fenetre

int	calculate_minimap_size(t_cub *cub)
{
	cub->minimap_width = cub->window_width;
	cub->minimap_height = cub->window_height;
	return (0);
}

//remet en noir les cases ou le player est passe

void	clear_minimap_image(t_cub *cub)
{
	int	x;
	int	y;

	y = 0;
	while (y < cub->minimap_height)
	{
		x = 0;
		while (x < cub->minimap_width)
		{
			put_pixel_to_image(cub, x, y, 0x808080);
			x++;
		}
		y++;
	}
}

//dessine direct dans la memoire

void	put_pixel_to_image(t_cub *cub, int x, int y, int color)
{
	char	*dst;

	if (!cub->minimap_data)
		return ;
	if (x < 0 || x >= cub->minimap_width)
		return ;
	if (y < 0 || y >= cub->minimap_height)
		return ;
	dst = cub->minimap_data + (y * cub->minimap_line_len);
	dst += (x * (cub->minimap_bpp / 8));
	*(unsigned int *)dst = color;
}
