/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 08:50:56 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 18:42:00 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	get_texture_pixel(t_cub *cub, int tex_x, int tex_y)
{
	char	*texture_data;
	int		bpp;
	int		line_len;
	int		endian;
	void	*current_texture;

	current_texture = get_wall_texture(cub);
	texture_data = mlx_get_data_addr(current_texture,
			&bpp, &line_len, &endian);
	if (tex_x < 0 || tex_x >= TEXT_SIZE || tex_y < 0 || tex_y >= TEXT_SIZE)
		return (0xFF0000);
	cub->pixel = texture_data + (tex_y * line_len + tex_x * (bpp / 8));
	cub->color = *(int *)cub->pixel;
	return (cub->color);
}

//creer image au debut du programme
//faire parsing le path existe

void	init_textures(t_cub *cub)
{
	int	tmp;

	tmp = TEXT_SIZE;
	cub->img_texture_north = mlx_xpm_file_to_image(cub->mlx_ptr,
			"./textures/south.xpm", &tmp, &tmp);
	cub->img_texture_south = mlx_xpm_file_to_image(cub->mlx_ptr,
			"./textures/north.xpm", &tmp, &tmp);
	cub->img_texture_west = mlx_xpm_file_to_image(cub->mlx_ptr,
			"./textures/east.xpm", &tmp, &tmp);
	cub->img_texture_east = mlx_xpm_file_to_image(cub->mlx_ptr,
			"./textures/west.xpm", &tmp, &tmp);
	if (!cub->img_texture_north || !cub->img_texture_south
		|| !cub->img_texture_west || !cub->img_texture_east)
	{
		printf("Error in charging textures\n");
		exit(1);
	}
}


//derniere minute fix pour random caracs

int	check_caracs(t_cub *cub)
{
	int	x = 0;
	int	y = 0;
	while(cub->map[x])
	{
		y = 0;
		while(cub->map[x][y])
		{
			if (is_valid_char(cub->map[x][y]) == 1)
			{
				printf("Error :\nInvalid character in file\n");
				close_event(cub);
			}
			y++;
		}
		x++;
	}
	return (0);
}
