/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 01:17:23 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 19:06:37 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//changer pour clean exit

void	error_exit(t_cub *cub, char *msg)
{
	printf("%s", msg);
	close_event(cub);
	exit(EXIT_FAILURE);
}

void	cleanup_resources(t_cub *cub)
{
	int	i;

	if (cub->map_cpy && cub->map_cpy != cub->map)
	{
		i = 0;
		while (i < cub->map_height && cub->map_cpy[i])
		{
			free(cub->map_cpy[i]);
			i++;
		}
		free(cub->map_cpy);
	}
	if (cub->map)
	{
		i = 0;
		while (i < cub->map_height && cub->map[i])
		{
			free(cub->map[i]);
			i++;
		}
		free(cub->map);
	}
	if (cub->minimap_img)
		mlx_destroy_image(cub->mlx_ptr, cub->minimap_img);
}

int	close_event(t_cub *cub)
{
	if (cub->texture_north)
		free(cub->texture_north);
	if (cub->texture_south)
		free(cub->texture_south);
	if (cub->texture_east)
		free(cub->texture_east);
	if (cub->texture_west)
		free(cub->texture_west);
	if (cub->img_texture_north)
		mlx_destroy_image(cub->mlx_ptr, cub->img_texture_north);
	if (cub->img_texture_south)
		mlx_destroy_image(cub->mlx_ptr, cub->img_texture_south);
	if (cub->img_texture_east)
		mlx_destroy_image(cub->mlx_ptr, cub->img_texture_east);
	if (cub->img_texture_west)
		mlx_destroy_image(cub->mlx_ptr, cub->img_texture_west);
	cleanup_resources(cub);
	if (cub->win_ptr)
		mlx_destroy_window(cub->mlx_ptr, cub->win_ptr);
	if (cub->img_texture_north)
	{
		mlx_destroy_image(cub->mlx_ptr, cub->img_texture_north);
		cub->img_texture_north = NULL;
	}
	exit(0);
}

//touche echap

int	esc_keypress(t_cub *cub)
{
	printf("I thought you liked my game..\n");
	close_event(cub);
	return (0);
}

//strlen avec un int pour faciliter

int	ft_intstrlen(char *str)
{
	int	len;

	len = 0;
	while (str[len])
		len++;
	return (len);
}
